/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#ifndef IDECK_LAB_OWNED_TITLE_PATH_H
#define IDECK_LAB_OWNED_TITLE_PATH_H

#define IDECK_OWNED_TITLE_PREFIX "library/steamapps/compatdata/480/pfx"
#define IDECK_OWNED_TITLE_EXE "C:\\SteamLibrary\\steamapps\\common\\Owned fixture\\bin\\owned.exe"
#define IDECK_OWNED_TITLE_CWD "C:\\SteamLibrary\\steamapps\\common\\Owned fixture\\data"

/* control_root is a newly created, app-owned private directory. Both input
 * files are pinned resources of the diagnostic build. Uses only the fixed
 * owned PE, and neither reads nor stages any real Steam title or account. */
int ideck_lab_owned_title_prepare(const char *control_root,
                                 const char *template_archive, const char *owned_pe);

#endif
