# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
import shutil

def stage(here,app,main,prep,once,sha):
    reserve=here/'LabTitleReserve.inc'
    shutil.copyfile(reserve,app/reserve.name)
    s='#include "LabTitleReserve.inc"\n'+main.read_text()
    s=once(s,'                if (hold != KERN_SUCCESS) {','''                if (hold == KERN_SUCCESS && [arguments containsObject:@"linux-steam-original-ratatan"]) {
                    hold = ideck_title_span_prepare();
                    snprintf(receipt, sizeof receipt, "IDECK_LAB_TITLE_SPAN_V1 status=%d bytes=%llu",
                             hold, hold == KERN_SUCCESS ? (unsigned long long)title_span_bytes : 0ull);
                    ideck_native_log_line(receipt);
                }
                if (hold != KERN_SUCCESS) {''')
    main.write_text(s)
    header = app/'Madeira-Bridging-Header.h'
    if header.exists():
        with header.open('a') as f:
            f.write('\nint ideck_title_release_spare(void);\n')
            f.write('int ideck_title_span_arm_loader(unsigned long long *freed, unsigned long long *held);\n')
            f.write('int ideck_title_span_after_join(void);\n')
        prep['inputs_sha256'][header.name]=sha(header)
    prep['inputs_sha256'][reserve.name]=sha(reserve)
    prep['inputs_sha256']['stage217.py']=sha(here/'stage217.py')
