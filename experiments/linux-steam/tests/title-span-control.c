/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#include <assert.h>
#include "LabTitleReserve.inc"
int main(void) {
    assert(ideck_title_span_release()!=KERN_SUCCESS);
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
    assert(ideck_title_span_release()!=KERN_SUCCESS);
    assert(ideck_title_span_prepare()!=KERN_SUCCESS);
}
