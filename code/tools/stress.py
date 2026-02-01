import os
import sys
import glob
import subprocess
import argparse
import time
from termcolor import colored

TIMEOUT = 10  # seconds per test

def format_time(ms):
    if ms < 1000:
        return f"{ms:.2f} ms"
    secs = ms / 1000
    if secs < TIMEOUT:
        return f"{secs:.2f} s"
    return None  # indicate “too big”

def compile_program(source, output, flags):
    print(colored(f"Compiling {source}...", 'yellow', attrs=['bold']))
    p = subprocess.run(flags + ['-o', output, source], capture_output=True, text=True)
    if p.returncode:
        print(colored(f"✗ Error compiling {source}:", 'red', attrs=['bold']))
        print(p.stderr)
        sys.exit(1)
    print(colored(f"✓ {os.path.basename(source)} → {os.path.basename(output)}", 'green', attrs=['bold']))

def print_failure(input_data, got, expected, name):
    header = colored(f"==== Test Case: {name} ====", 'yellow', attrs=['bold'])
    print(f"\n{header}\n{input_data.strip() or '<empty>'}")
    print(colored("==== Got ====", 'red', attrs=['bold']))
    print(got.strip() or "<no output>")
    print(colored("==== Expect ====", 'green', attrs=['bold']))
    print(expected.strip() or "<no output>")
    print(colored("="*30, 'yellow', attrs=['bold']))

def main():
    p = argparse.ArgumentParser()
    p.add_argument('-u', required=True, help="user solution .cpp")
    p.add_argument('-c', required=True, help="correct solution .cpp")
    dbg = p.add_mutually_exclusive_group()
    dbg.add_argument('-d', '--debug', action='store_true')
    dbg.add_argument('-nd', '--no-debug', action='store_true')
    p.add_argument('-t', '--timing', action='store_true',
                   help="print total runtime for user & correct")
    args = p.parse_args()

    build = os.path.expanduser('~/tmp/.build')
    os.makedirs(build, exist_ok=True)
    sol_bin = os.path.join(build, 'user.out')
    cor_bin = os.path.join(build, 'correct.out')

    # choose compile flags
    if args.debug:
        flags = ['g++','-std=c++23','-g','-DDEBUG','-Wall','-Wextra','-Wshadow',
                 '-static-libstdc++','-fsanitize=address,undefined']
    else:
        flags = ['g++','-O2']

    compile_program(args.u, sol_bin, flags)
    compile_program(args.c, cor_bin, flags)

    tests = sorted(glob.glob('./tests/*.in'),
                   key=lambda f: int(os.path.splitext(os.path.basename(f))[0]))
    if not tests:
        print(colored("✗ No tests found", 'red', attrs=['bold']))
        sys.exit(1)

    total_user = 0.0
    total_cor = 0.0

    for idx, tf in enumerate(tests, 1):
        name = os.path.basename(tf)
        with open(tf) as f:
            inp = f.read()

        # user run
        sys.stdout.write(f"\r\033[K{colored(f'Running (user):    {name}', 'blue', attrs=['bold'])}")
        sys.stdout.flush()
        t0 = time.perf_counter()
        try:
            sol = subprocess.run([sol_bin], input=inp, text=True,
                                 capture_output=True, timeout=TIMEOUT)
        except subprocess.TimeoutExpired:
            print(colored(f"\n⌛ User timeout on {name}", 'red', attrs=['bold']))
            print_failure(inp, "TIMEOUT", "", name)
            sys.exit(1)
        t1 = time.perf_counter()

        if sol.returncode:
            print(colored(f"\n✗ User crashed on {name} (code {sol.returncode})", 'red', attrs=['bold']))
            print_failure(inp, sol.stdout + sol.stderr, "", name)
            sys.exit(1)

        dur_user = (t1 - t0) * 1000
        ft = format_time(dur_user)
        if ft is None:
            print(colored(f"\n✗ User exceeded timeout on {name}", 'red', attrs=['bold']))
            print_failure(inp, sol.stdout, "", name)
            sys.exit(1)
        total_user += dur_user

        # correct run
        sys.stdout.write(f"\r\033[K{colored(f'Running (correct): {name}', 'magenta', attrs=['bold'])}")
        sys.stdout.flush()
        t0 = time.perf_counter()
        try:
            cor = subprocess.run([cor_bin], input=inp, text=True,
                                 capture_output=True, timeout=TIMEOUT)
        except subprocess.TimeoutExpired:
            print(colored(f"\n⌛ Correct timeout on {name}", 'red', attrs=['bold']))
            sys.exit(1)
        t1 = time.perf_counter()

        if cor.returncode:
            print(colored(f"\n✗ Correct crashed on {name}", 'red', attrs=['bold']))
            sys.exit(1)

        dur_cor = (t1 - t0) * 1000
        ftc = format_time(dur_cor)
        if ftc is None:
            print(colored(f"\n✗ Correct exceeded timeout on {name}", 'red', attrs=['bold']))
            sys.exit(1)
        total_cor += dur_cor

        # compare outputs
        if sol.stdout != cor.stdout:
            print()  # newline before failure block
            print_failure(inp, sol.stdout, cor.stdout, name)
            sys.exit(1)

    # all passed
    print(colored("\n✓ All tests passed!", 'green', attrs=['bold']))
    if args.timing:
        print(colored(f"Total (user):    {format_time(total_user)}", 'blue'))
        print(colored(f"Total (correct): {format_time(total_cor)}", 'magenta'))

if __name__ == "__main__":
    main()
