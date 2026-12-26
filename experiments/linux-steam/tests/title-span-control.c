/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#include <assert.h>
#include "LabTitleReserve.inc"
#include <string.h>
unsigned long madeira_early_pool_size;
static void *reserve(void *out) {
    *(int *)out = ideck_title_span_on_reserve();
    return NULL;
}

int main(int argc, char **argv) {
    assert(ideck_title_release_spare() == KERN_INVALID_ARGUMENT);
    if (argc == 3) {
        unsigned int mib = 0;
        assert(sscanf(argv[1], "%u", &mib) == 1);
        madeira_early_pool_size = (unsigned long)mib << 20;
        assert(ideck_title_span_prepare() == KERN_SUCCESS);
        bool expected = mib >= 256 && mib < 512;
        assert((title_spare != 0) == expected);
        if (expected) {
            assert(spare_status == KERN_SUCCESS);
            assert(ideck_title_span_arm() != KERN_SUCCESS);
            if (!strcmp(argv[2], "changed")) {
                vm_address_t spare = title_spare;
                title_spare += 0x4000;
                assert(ideck_title_release_spare() == KERN_INVALID_ADDRESS);
                title_spare = spare;
                assert(validate_hold_locked(spare, spare_bytes, spare_tag, false) == KERN_SUCCESS);
                assert(ideck_title_release_spare() == KERN_INVALID_ARGUMENT);
                assert(ideck_title_span_arm() != KERN_SUCCESS);
                return 0;
            }
        }
        assert(ideck_title_release_spare() == (expected ? KERN_SUCCESS : -1));
        assert(!title_spare && ideck_title_release_spare() == KERN_INVALID_ARGUMENT);
        assert(ideck_title_span_arm() == KERN_SUCCESS);
        assert(ideck_title_span_on_reserve() == KERN_SUCCESS);
        return 0;
    }
    assert(ideck_title_span_on_reserve()!=KERN_SUCCESS);
    assert(ideck_title_span_gap()==-1);
    assert(ideck_title_span_arm()!=KERN_SUCCESS);
    assert(!ideck_title_span_prepare());
    assert(ideck_title_span_on_reserve()==-1);
    assert(title_span && !(title_span & 0xffff));
    assert(ideck_title_span_prepare()!=KERN_SUCCESS);
    vm_address_t orig=title_span;
    title_span+=0x4000;
    assert(ideck_title_span_on_reserve()!=KERN_SUCCESS);
    assert(ideck_title_span_arm()!=KERN_SUCCESS);
    title_span=orig;
    assert(ideck_title_span_arm()==KERN_SUCCESS);
    assert(ideck_title_span_arm()!=KERN_SUCCESS);
    assert(title_span==orig && ideck_title_span_gap()==-1);
    if (argc == 2 && !strcmp(argv[1], "changed-owner")) {
        // Shift the recorded start after arming. The mapping must survive.
        title_span += 0x4000;
        assert(ideck_title_span_on_reserve() == KERN_INVALID_ADDRESS);
        title_span = orig;
        assert(title_span_validate_locked(false) == KERN_SUCCESS);
        assert(ideck_title_span_arm() != KERN_SUCCESS);
        assert(ideck_title_span_on_reserve() == -1);
        assert(ideck_title_span_gap() == -1);
        assert(vm_deallocate(mach_task_self(), orig, title_span_bytes) == KERN_SUCCESS);
        return 0;
    }
    assert(argc == 1);
    pthread_t workers[8];
    int results[8], released = 0;
    for (int i = 0; i < 8; ++i)
        assert(!pthread_create(&workers[i], NULL, reserve, &results[i]));
    for (int i = 0; i < 8; ++i) {
        assert(!pthread_join(workers[i], NULL));
        assert(results[i] == KERN_SUCCESS || results[i] == -1);
        released += results[i] == KERN_SUCCESS;
    }
    assert(released == 1 && !title_span);
    assert(ideck_title_span_gap() == (long long)title_span_bytes);
    // A read-only observation must account for a mapping inside the gap.
    vm_address_t mid = orig + title_span_bytes/2;
    if (vm_allocate(mach_task_self(), &mid, 65536, VM_FLAGS_FIXED) != KERN_SUCCESS)
        return 2;
    assert(ideck_title_span_gap() == (long long)title_span_bytes/2);
    assert(vm_deallocate(mach_task_self(), mid, 65536)==KERN_SUCCESS);
    assert(ideck_title_span_gap() == (long long)title_span_bytes);
    assert(ideck_title_span_arm()!=KERN_SUCCESS);
    assert(ideck_title_span_on_reserve()==-1);
    assert(ideck_title_span_prepare()!=KERN_SUCCESS);
}
