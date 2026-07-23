"""
write python script that generates 1 test case per file in following format.
output file is named as #.in  inside ./tests folder (# is the numebr of file)
Note that it should remove all the *.in files inside the test folder first
each test case start with 1 as first line

"""

# generate_tests.py
import os
import random

NUM_TESTS = 1000  # change as needed
MAX_N = 20

os.makedirs("tests", exist_ok=True)

for tc in range(1, NUM_TESTS + 1):
    n = random.randint(1, MAX_N)

    with open(f"tests/{tc}.in", "w") as f:
        f.write("1\n")          # T
        f.write(f"{n}\n")
        arr = [str(random.randint(1, n)) for _ in range(n)]
        f.write(" ".join(arr) + "\n")

print(f"Generated {NUM_TESTS} test files in ./tests")
