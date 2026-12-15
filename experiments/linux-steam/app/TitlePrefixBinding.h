/* SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception */
#ifndef IDECK_TITLE_PREFIX_BINDING_H
#define IDECK_TITLE_PREFIX_BINDING_H

#include "GameFiles.h"
#include "LaunchProtocol.h"

/* Native, unpublished prefix only. The caller owns staging and the library
 * capability, and has captured the original executable and working directory.
 * The explicit storage operation does not grant Wine or Steam authorization. */
int ideck_title_prefix_publish(int staging_parent, const char *staging_name,
                              int library, const struct ideck_launch_request *request,
                              const struct ideck_game_files *original, int *published);

/* Check the exact canonical prefix and its one title mapping against the
 * captured native descriptors. An exclusive writer is still needed to launch. */
int ideck_title_prefix_check(int prefix, int library,
                            const struct ideck_launch_request *request,
                            const struct ideck_game_files *original);

#endif
