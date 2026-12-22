#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later WITH Madeira-Converter-Exception
"""No real USB device or socket required."""
import asyncio
import gc
from relay_tasks import RelayTasks


async def check():
    seen = []
    active = asyncio.Event()

    async def listen(source, dest):
        assert source == 'selected' and dest == 'local'
        try:
            active.set()
            await asyncio.get_running_loop().create_future()
        finally:
            seen.append('closed')

    owner = RelayTasks(listen)
    owner('selected', 'local')
    await asyncio.wait_for(active.wait(), 1)
    for _ in range(5):
        gc.collect()
        await asyncio.sleep(0)
        assert len(owner.pending) == 1 and not seen
    await asyncio.wait_for(owner.stop(), 1)
    assert not owner.pending and seen == ['closed']
    await owner.stop()
    assert seen == ['closed']


asyncio.run(check())
