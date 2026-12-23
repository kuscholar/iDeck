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
static const vm_size_t title_span_bytes = 1120ULL << 20;
static const unsigned title_span_tag = VM_MEMORY_APPLICATION_SPECIFIC_14;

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
        if (status == KERN_SUCCESS) title_span = address;
    }
    pthread_mutex_unlock(&title_span_lock);
    return status;
}

// Caller owns title_span_lock. Verify the entire tagged mapping both
// when arming and immediately before the single attempted release.
static int title_span_validate_locked(bool release)
{
    int status = KERN_INVALID_ARGUMENT;
    if (title_span) {
        vm_address_t address = title_span;
        vm_size_t size = 0;
        natural_t depth = 0;
        vm_region_submap_info_data_64_t info = {0};
        mach_msg_type_number_t count = VM_REGION_SUBMAP_INFO_COUNT_64;
        status = vm_region_recurse_64(mach_task_self(), &address, &size, &depth,
                                        (vm_region_recurse_info_t)&info, &count);
        if (status == KERN_SUCCESS) {
            if (depth || info.is_submap || address != title_span || size != title_span_bytes ||
                info.user_tag != title_span_tag || info.protection != VM_PROT_NONE ||
                info.max_protection != VM_PROT_NONE || info.inheritance != VM_INHERIT_NONE)
                status = KERN_INVALID_ADDRESS;
            else if (release)
                status = vm_deallocate(mach_task_self(), address, size);
        }
        if (release && status == KERN_SUCCESS) {
            released_title_span = title_span;
            title_span = 0;
        }
    }
    return status;
}

int ideck_title_span_arm(void)
{
    pthread_mutex_lock(&title_span_lock);
    int status = (title_span_armed || title_span_attempted) ? KERN_INVALID_ARGUMENT : title_span_validate_locked(false);
    if (status == KERN_SUCCESS) title_span_armed = true;
    pthread_mutex_unlock(&title_span_lock);
    return status;
}

// Invoked only for a local unhinted 0x1ffff000 no-access reserve.
// A failed owner check preserves the mapping. Wine decides whether
// and where the request succeeds, irrespective of our result.
int ideck_title_span_on_reserve(void)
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

// Measure only the previous hold. An unmapped interval can still be
// unavailable to Wine. Never use a sample to authorize an allocation.
long long ideck_title_span_gap(void)
{
    pthread_mutex_lock(&title_span_lock);
    vm_address_t cursor = released_title_span;
    pthread_mutex_unlock(&title_span_lock);
    if (!cursor || cursor + title_span_bytes < cursor) return -1;
    const vm_address_t end = cursor + title_span_bytes;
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
