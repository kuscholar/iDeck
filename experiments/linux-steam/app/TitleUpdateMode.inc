            if ([arguments containsObject:@"linux-steam-ratatan-update-only"]) {
                extern int ideck_title_update_before_mount(void);
                BOOL eligible = [NSBundle.mainBundle.bundleIdentifier isEqualToString:@"com.kuschqin.ideck.freshtest"] &&
                    [arguments containsObject:@"linux-steam-retained-frontend"] &&
                    ![arguments containsObject:@"linux-steam-owned-title-path-control"] &&
                    ![arguments containsObject:@"linux-steam-shared-hold-control"] &&
                    !strcmp(ideck_linux_lab_stage(), "idle");
                if (!eligible || !ideck_title_update_before_mount()) {
                    self.window.rootViewController=[UIViewController new];
                    [self.window makeKeyAndVisible];
                    return;
                }
                ideck_native_log_line("IDECK_LAB_TITLE_UPDATE_ONLY_V1 prefix_read_only=1 wine=0");
            }
