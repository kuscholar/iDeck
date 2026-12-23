/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#include <assert.h>
#include "LabTitleReserve.inc"
int main(void) {
    assert(ideck_title_span_release()!=KERN_SUCCESS);
    assert(ideck_title_span_gap()==-1);
    assert(!ideck_title_span_prepare());
    assert(title_span && !(title_span & 0xffff));
    assert(ideck_title_span_prepare()!=KERN_SUCCESS);
    vm_address_t orig=title_span;
    title_span+=0x4000;
    assert(ideck_title_span_release()!=KERN_SUCCESS);
    title_span=orig;
    int status=ideck_title_span_release();
    printf("release %d\n", status);
    assert(status==KERN_SUCCESS && !title_span);
    assert(ideck_title_span_gap() == (long long)title_span_bytes);
    // A read-only observation must account for a mapping inside the gap.
    vm_address_t mid = orig + title_span_bytes/2;
    if (vm_allocate(mach_task_self(), &mid, 65536, VM_FLAGS_FIXED) != KERN_SUCCESS)
        return 2;
    assert(ideck_title_span_gap() == (long long)title_span_bytes/2);
    assert(vm_deallocate(mach_task_self(), mid, 65536)==KERN_SUCCESS);
    assert(ideck_title_span_gap() == (long long)title_span_bytes);
    assert(ideck_title_span_release()!=KERN_SUCCESS);
    assert(ideck_title_span_prepare()!=KERN_SUCCESS);
}
