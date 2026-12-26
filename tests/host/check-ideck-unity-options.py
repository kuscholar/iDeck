#!/usr/bin/env python3
"""Exercise the Steam64 Crab Game argument policy on synthetic UTF-16 inputs."""
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
code = r'''
#include <assert.h>
#include <stdio.h>
#include "ideck_unity_allocator.h"

static uint16_t path[128], args[32768];

static size_t wide(uint16_t *out, const char *s) {
    size_t i = 0;
    for (; s[i]; i++) out[i] = (unsigned char)s[i];
    out[i] = 0;
    return i;
}

int main(void) {
    const char *game = "C:\\Steam\\STEAMAPPS\\common\\Crab Game\\Crab Game.exe";
    const char *prefix = "/tmp/wine-steam64";
    const char *defaults = "-systemallocator -force-gfx-direct";
    size_t n = wide(path, game);
    size_t length = wide(args, "game.exe");
    #define options() ideck_unity_allocator("1","1",prefix,path,n,args,length)
    assert(!strcmp(options(), "-systemallocator -force-gfx-direct -job-worker-count 1"));
    assert(!ideck_unity_allocator("0","1",prefix,path,n,args,length));
    assert(!ideck_unity_allocator("1","0",prefix,path,n,args,length));
    prefix = "/tmp/wine";
    assert(!options());
    prefix = "/tmp/wine-steam64";
    n = wide(path, "C:/Steam/steamapps/common/Other/Crab Game.exe");
    assert(!options());
    n = wide(path, game);
    length = wide(args, "game.exe -JOB-WORKER-COUNT 3");
    assert(!strcmp(options(), defaults));
    length = wide(args, "game.exe \"-background-job-worker-count\" 4");
    assert(!strcmp(options(), defaults));
    length = wide(args, "game.exe -job-worker-count 2 -force-gfx-direct");
    assert(!options());
    length = wide(args, "game.exe -systemallocator");
    assert(!options());
    length = wide(args, "game.exe -force-device-index 2");
    assert(!options());
    length = wide(args, "game.exe -other");
    args[1] = 0;
    assert(!options());
    for (length = 0; length < 32767; length++) args[length] = 'x';
    assert(!options());
    puts("PASS Crab Game worker defaults and explicit launch options");
}
'''
with tempfile.TemporaryDirectory() as directory:
    source = Path(directory) / 'options.c'
    source.write_text(code)
    binary = source.with_suffix('')
    subprocess.run(['clang', '-Wall', '-Wextra', '-Werror', '-fsanitize=address,undefined',
                    '-I', str(root / 'build/ntdll-unix'), str(source), '-o', str(binary)], check=True)
    subprocess.run([str(binary)], check=True)
