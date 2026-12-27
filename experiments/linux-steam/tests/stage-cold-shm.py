# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Apply only to disposable copies of the original Ratatan Lab inputs."""
def stage(tool, main):
    def insert(text, anchor, replacement):
        if text.count(anchor) != 1:
            raise ValueError('Review the cold launch path')
        return text.replace(anchor, replacement)

    install = 'int ideck_tool_install(const struct ideck_tool_payload *payload, int *created) {'
    tool = insert(tool, install, '#include "LabColdShm.inc"\n' + install)
    tool = insert(tool, '        return install_play_probe(payload, payload->play_sdk, payload->play_sdk_size, created);',
                  '''    {
        int result = install_play_probe(payload, payload->play_sdk, payload->play_sdk_size, created);
        if (!result) ideck_reclaim_cold_shm();
        return result;
    }''')
    marker = '                    hold = ideck_title_span_prepare();'
    main = insert(main, marker, marker + '''
                    if (hold == KERN_SUCCESS &&
                        [NSBundle.mainBundle.bundleIdentifier isEqualToString:@"com.kuschqin.ideck.freshtest"] &&
                        [arguments containsObject:@"linux-steam-retained-frontend"] &&
                        ![arguments containsObject:@"linux-steam-owned-http-diagnostics"] &&
                        !strcmp(ideck_linux_lab_stage(), "idle")) {
                        extern void ideck_arm_cold_shm(void);
                        ideck_arm_cold_shm();
                    }''')
    return tool, main
