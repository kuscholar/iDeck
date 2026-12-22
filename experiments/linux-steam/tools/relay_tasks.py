# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""Own the private Air relay's connections until completion or shutdown.

Pass RelayTasks(existing_scoped_handler) to asyncio.start_unix_server.
Close the server before awaiting stop(). Never change endpoint filtering.
"""
import asyncio


class RelayTasks:
    def __init__(self, handler):
        self.handler = handler
        self.pending = set()
        self.stopping = False

    def __call__(self, reader, writer):
        if self.stopping:
            writer.close()
            return
        task = asyncio.create_task(self.handler(reader, writer))
        self.pending.add(task)
        task.add_done_callback(self.pending.discard)

    async def stop(self):
        self.stopping = True
        tasks = tuple(self.pending)
        for task in tasks:
            task.cancel()
        await asyncio.gather(*tasks, return_exceptions=True)
