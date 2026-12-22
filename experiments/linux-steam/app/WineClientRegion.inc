/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
/* Compile only in the private Wine Unix translation unit. Wine's
 * guards validate the fixed x64 parameter blocks, title/version strings
 * and factory result. This function neither transfers nor persists data. */
int ideck_client_region(const void *ptr, size_t bytes, int write) {
    if (!ptr || !bytes || bytes>32 || (uintptr_t)ptr>UINTPTR_MAX-bytes ||
        (write && bytes==sizeof(int) && (uintptr_t)ptr%_Alignof(int))) return 0;
    return write ? virtual_check_buffer_for_write((void *)ptr,bytes) :
                   virtual_check_buffer_for_read(ptr,bytes);
}
