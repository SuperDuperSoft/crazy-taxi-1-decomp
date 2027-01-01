#!/usr/bin/env python3
"""The boot code of Crazy Taxi 1 with OUR changed scheduler rule. Not an original compiler: the README names what it matches apart.
See docs/boot-scheduler-rule.md.

  boot_rule.py rule <kodachi checkout>     change the rule there (then: make RELEASE=r31)
  boot_rule.py link <folder with that shc> in a THROWAWAY clone whose `bash build.sh --sdk` says MATCH: builds the boot units with
                                           that compiler, everything else stays the original SDK's, links and compares the whole game
"""
import os, re, shutil, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
UNITS = ['ct1_0c010100', 'ct1_0c010f3c', 'ct1_0c011088', 'ct1_0c011980']


def rule(k):
    p = os.path.join(k, 'src/shcasm/sched/superscalar_alias.c')
    s = open(p).read()
    edits = [
        # a store is an instruction of a store group; sts.l pr,@-r15 is not one
        (r'(SHCASM_SS_IS_STORE\(writer\)) \|\| is_store == 1\b', r'\1'),
        # constant loads are not let past every store
        (r'if \(expr && find_substring\(expr, g_str_ss_dep_pc\)\) \{\s*continue;\s*\}', '(void)expr, (void)is_store, (void)is_access;'),
        # the other side is judged by its group too
        (r'(SHCASM_SS_GROUP_LAST_STORE\)) &&\s*is_access == 0\)', r'\1)'),
    ]
    for a, b in edits:
        s, n = re.subn(a, b, s)
        if n != 1:
            sys.exit('[ERROR] edit found %d times, not once: %s' % (n, a))
    open(p, 'w', newline='\n').write(s)
    print('changed', p)


def link(folder):
    if not shutil.which('wibo'):
        sys.exit('[ERROR] put wibo on PATH')
    shc = os.path.join(os.path.abspath(folder), 'shc')
    os.chdir(os.path.join(ROOT, 'ct1-us'))
    if open('build/out.bin', 'rb').read() != open('1ST_READ.BIN', 'rb').read():
        sys.exit('[ERROR] run `bash build.sh --sdk` first: it must say MATCH')
    shutil.copy(ROOT + '/ct1-us/boot/ct1_0c010f3c.c', 'src/')
    for u in UNITS:       # no original instructions kept in these units from here on
        p = 'src/%s.c' % u
        top, rest = open(p, encoding='latin1').read().split('\n', 1)
        top = re.sub(r' \+asmfunc=\S+', '', top)
        open(p, 'w', encoding='latin1', newline='\n').write(top + '\n' + rest)
    # bootInitBuffers is the last function of 0C010100's file: the same flags, and it needs bootCopyWords of that file in sight
    last = open(ROOT + '/ct1-us/boot/ct1_0c010c18.c').read()
    p = 'src/ct1_0c010100.c'
    s = open(p, encoding='latin1').read().replace('0C010100-0C010C18', '0C010100-0C010D20', 1)
    open(p, 'w', encoding='latin1', newline='\n').write(s.rstrip('\n') + '\n\n' + last[last.index('typedef struct'):])
    with open('symbols.txt', 'a', newline='\n') as f:      # addunit.py adds only the names at 0C addresses
        f.write('8C00E000 D_8c00e000\n')
    for u in ('ct1_0c010f3c', 'ct1_0c010100'):
        subprocess.run([sys.executable, '../tools/check/addunit.py', 'src/%s.c' % u], check=True)
    env = dict(l.strip().split('=', 1) for l in open('.env') if '=' in l and l[0] != '#')
    sdk = os.path.expandvars(os.environ.get('SDK_PATH') or env['SDK_PATH'].strip('"'))
    asmsh = subprocess.run(['find', sdk, '-iname', 'asmsh.exe', '-print', '-quit'], capture_output=True, text=True).stdout.strip()
    flags = open('tools/1-2-baseline/shc_flags.txt').read().split()
    rows = {l.split()[0]: l.split() for l in subprocess.run([sys.executable, 'tools/1-2-baseline/units.py', '--units'],
                                                          capture_output=True, text=True, check=True).stdout.splitlines()}
    env = dict(os.environ, SHC_TMP=os.path.abspath('build/tmp'), FILL_IMAGE='1ST_READ.BIN', FILL_BASE=open('BASE').read().strip())
    for u in UNITS:
        name, start, end, _, _, *opts = rows[u]
        o = 'build/obj/c_' + u
        inc = ['src'] + [d for d in ('src', 'modules', 'events', 'sdk/include', 'sdk') if os.path.isdir(d)]
        with open(o + '.sub', 'w') as f:
            f.write('\n'.join(['src/%s.c' % u, '-code=asm', '-object=%s.s' % o] + [x for x in flags if not x.startswith('-include')]
                              + ['-include=' + ','.join(inc)] + [x for x in opts if x[0] == '-']) + '\n')
        for x in (o + '.s', o + '_f.s', o + '.obj'):
            if os.path.exists(x):
                os.remove(x)
        subprocess.run([shc, '-subcommand=%s.sub' % o], check=True, env=env, stdout=subprocess.DEVNULL)
        fill = ['--' + x[1:] for x in opts if x[0] == '+' and not re.fullmatch(r'\+r\d\d', x)]
        subprocess.run([sys.executable, 'tools/1-2-baseline/fill.py', o + '.s', o + '_f.s', start, end] + fill, check=True, env=env)
        subprocess.run(['wibo', asmsh, (o + '_f.s').replace('/', '\\'), '-object=' + (o + '.obj').replace('/', '\\'), '-cpu=sh4',
                        '-endian=little'], check=True, stdout=subprocess.DEVNULL)
    os.remove('build/out.bin')      # a failed link must not leave the old image to compare
    r = subprocess.run(['bash', 'build.sh', '--sdk'], capture_output=True, text=True)
    if any(u in l for l in r.stdout.splitlines() for u in UNITS if 'compiled' in l):
        sys.exit('[ERROR] the SDK compiled a boot unit again: the result says nothing')
    print('\n'.join(r.stdout.splitlines()[-2:] + r.stderr.splitlines()[-3:]))
    subprocess.run(['sha256sum', 'build/out.bin', '1ST_READ.BIN', shc])
    if r.returncode or 'MATCH:' not in r.stdout or 'UNDEFINED' in r.stdout + r.stderr:
        sys.exit('[ERROR] no match')


if __name__ == '__main__':
    if len(sys.argv) != 3 or sys.argv[1] not in ('rule', 'link'):
        sys.exit(__doc__)
    {'rule': rule, 'link': link}[sys.argv[1]](sys.argv[2])
