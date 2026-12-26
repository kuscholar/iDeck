/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Private Lab only. Keep a single uncommitted span through Steam startup.
 * No fixed placement, address replacement, executable mapping or guest view.
 * A successful release is not evidence that Unity obtained this span. */
#include <mach/mach.h>
#include <mach/vm_statistics.h>
#include <pthread.h>
#include <stdbool.h>
#include <stdio.h>
static pthread_mutex_t title_span_lock = PTHREAD_MUTEX_INITIALIZER;
static vm_address_t title_span, released_title_span;
static bool title_span_used, title_span_armed, title_span_attempted;
enum { title_span_bytes = 1280U << 20 };
// The early reservation remains identical for both launch paths.
static const vm_size_t loader_gap_bytes = 64ULL << 20;
static vm_size_t retained_bytes = title_span_bytes;
static const unsigned title_span_tag = VM_MEMORY_APPLICATION_SPECIFIC_14;

// For an original-title run the RX pool and its RW alias occupy distinct
// address ranges. Preserve one spare gap only on a short early reservation.
// No access, no fixed placement, no retries and no changes to JIT policy.
extern unsigned long madeira_early_pool_size;
static vm_address_t title_spare;
static const vm_size_t spare_bytes = 256ULL << 20;
static const unsigned spare_tag = VM_MEMORY_APPLICATION_SPECIFIC_13;
static int spare_status = -1;
static bool spare_consumed;

static int ideck_title_span_prepare(void)
{
    pthread_mutex_lock(&title_span_lock);
    int status = KERN_INVALID_ARGUMENT;
    if (!title_span_used) {
        title_span_used = true;
        vm_address_t address = 0;
        status = vm_map(mach_task_self(), &address, title_span_bytes, 0xffff,
                             VM_FLAGS_ANYWHERE | VM_MAKE_TAG(title_span_tag),
                             MEMORY_OBJECT_NULL, 0, FALSE, VM_PROT_NONE, VM_PROT_NONE,
                             VM_INHERIT_NONE);
        if (status == KERN_SUCCESS) {
            title_span = address;
            if (madeira_early_pool_size >= spare_bytes &&
                madeira_early_pool_size < spare_bytes * 2) {
                vm_address_t spare = 0;
                spare_status = vm_map(mach_task_self(), &spare, spare_bytes, 0xffff,
                                      VM_FLAGS_ANYWHERE | VM_MAKE_TAG(spare_tag),
                                      MEMORY_OBJECT_NULL, 0, FALSE, VM_PROT_NONE,
                                      VM_PROT_NONE, VM_INHERIT_NONE);
                if (spare_status == KERN_SUCCESS) title_spare = spare;
            }
        }
    }
    pthread_mutex_unlock(&title_span_lock);
    return status;
}

// Caller owns title_span_lock. Verify the entire tagged mapping both
// when arming and immediately before the single attempted release.
static int validate_hold_locked(vm_address_t base, vm_size_t bytes, unsigned tag, bool release)
{
    int status = KERN_INVALID_ARGUMENT;
    if (base) {
        vm_address_t address = base;
        vm_size_t size = 0;
        natural_t depth = 0;
        vm_region_submap_info_data_64_t info = {0};
        mach_msg_type_number_t count = VM_REGION_SUBMAP_INFO_COUNT_64;
        status = vm_region_recurse_64(mach_task_self(), &address, &size, &depth,
                                        (vm_region_recurse_info_t)&info, &count);
        if (status == KERN_SUCCESS) {
            if (depth || info.is_submap || address != base || size != bytes ||
                info.user_tag != tag || info.protection != VM_PROT_NONE ||
                info.max_protection != VM_PROT_NONE || info.inheritance != VM_INHERIT_NONE)
                status = KERN_INVALID_ADDRESS;
            else if (release)
                status = vm_deallocate(mach_task_self(), address, size);
        }
    }
    return status;
}

// -1 means a second gap was unnecessary or the optional hold failed.
// A changed mapping must survive and blocks the run. A successful return
// only frees the placeholder. Madeira must still obtain both mappings.
int ideck_title_release_spare(void)
{
    pthread_mutex_lock(&title_span_lock);
    int status = KERN_INVALID_ARGUMENT;
    if (title_span && !spare_consumed && !title_span_armed && !title_span_attempted) {
        spare_consumed = true;
        status = title_spare ? validate_hold_locked(title_spare, spare_bytes, spare_tag, true) : -1;
        if (status == KERN_SUCCESS) title_spare = 0;
    }
    pthread_mutex_unlock(&title_span_lock);
    return status;
}

static int title_span_validate_locked(bool release)
{
    int status = validate_hold_locked(title_span, retained_bytes, title_span_tag, release);
    if (title_span) {
        if (release && status == KERN_SUCCESS) {
            released_title_span = title_span;
            title_span = 0;
        }
    }
    return status;
}

// Optional loader control for the original Lab title. Release the tail
// only after validating the whole hold. Revalidate the shorter mapping
// before arming. No later cleanup or gap measurement owns the tail.
static int arm_title_locked(unsigned long long *freed)
{
    if (title_spare || title_span_armed || title_span_attempted)
        return KERN_INVALID_ARGUMENT;
    int status = title_span_validate_locked(false);
    if (status != KERN_SUCCESS) return status;
    if (freed) {
        title_span_attempted = true;
        vm_size_t keep = title_span_bytes - loader_gap_bytes;
        status = vm_deallocate(mach_task_self(), title_span + keep, loader_gap_bytes);
        if (status != KERN_SUCCESS) return status;
        *freed = loader_gap_bytes;
        retained_bytes = keep;
        status = title_span_validate_locked(false);
        if (status != KERN_SUCCESS) return status;
        title_span_attempted = false;
    }
    title_span_armed = true;
    return KERN_SUCCESS;
}

int ideck_title_span_arm(void)
{
    pthread_mutex_lock(&title_span_lock);
    int status = arm_title_locked(NULL);
    pthread_mutex_unlock(&title_span_lock);
    return status;
}

int ideck_title_span_arm_loader(unsigned long long *freed, unsigned long long *held)
{
    if (!freed || !held || freed == held) return KERN_INVALID_ARGUMENT;
    *freed = *held = 0;
    pthread_mutex_lock(&title_span_lock);
    int status = arm_title_locked(freed);
    if (status == KERN_SUCCESS) *held = retained_bytes;
    pthread_mutex_unlock(&title_span_lock);
    return status;
}

// The first eligible caller consumes the arm. Even if validation
// fails, a later caller cannot retry against a changed mapping.
static int release_armed_title_span(void)
{
    pthread_mutex_lock(&title_span_lock);
    int status = -1;
    if (title_span_armed) {
        title_span_armed = false;
        title_span_attempted = true;
        status = title_span_validate_locked(true);
    }
    pthread_mutex_unlock(&title_span_lock);
    return status;
}

// Invoked only for a local unhinted 0x1ffff000 no-access reserve.
// Wine still decides whether and where its request succeeds.
int ideck_title_span_on_reserve(void)
{
    return release_armed_title_span();
}

// An early loader exit may precede the first reserve. The caller checks
// the attempt, title and server joins and live owner before returning
// unused address space to the process. No Wine view is released here.
int ideck_title_span_after_join(void)
{
    return release_armed_title_span();
}

// Measure only the previous hold. An unmapped interval can still be
// unavailable to Wine. Never use a sample to authorize an allocation.
long long ideck_title_span_gap(void)
{
    pthread_mutex_lock(&title_span_lock);
    vm_address_t cursor = released_title_span;
    vm_size_t bytes = retained_bytes;
    pthread_mutex_unlock(&title_span_lock);
    if (!cursor || cursor + bytes < cursor) return -1;
    const vm_address_t end = cursor + bytes;
    vm_size_t largest = 0;
    for (unsigned step = 0; step < 128 && cursor < end; ++step) {
        vm_address_t address = cursor;
        vm_size_t size = 0;
        natural_t depth = 0;
        vm_region_submap_info_data_64_t info = {0};
        mach_msg_type_number_t count = VM_REGION_SUBMAP_INFO_COUNT_64;
        int status = vm_region_recurse_64(mach_task_self(), &address, &size, &depth,
                                          (vm_region_recurse_info_t)&info, &count);
        if (status == KERN_INVALID_ADDRESS) {
            // No later map. The entire remaining interval was held earlier.
            return end - cursor > largest ? end - cursor : largest;
        }
        if (status != KERN_SUCCESS || !size || address + size < address ||
            address + size <= cursor) return -1;
        vm_address_t next = address < end ? address : end;
        if (next > cursor && next - cursor > largest) largest = next - cursor;
        cursor = address + size;
    }
    if (cursor < end) return -1;
    return (long long)largest;
}
