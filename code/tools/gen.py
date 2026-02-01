"""
write python script that generates 1 test case per file in following format.
output file is named as #.in  inside ./tests folder (# is the numebr of file)
each test case start with 1 as first line

"""
import os
import random

# --- Configuration ---
# The total number of test case files you want to generate.
NUM_FILES = 1000

# The directory where the test files will be saved.
OUTPUT_DIR = "tests"

# The constraints for the numbers x and y.
MIN_VAL = 1
MAX_VAL = 5000
# --- End of Configuration ---

def generate_test_cases():
    """
    Generates a specified number of test case files in a designated folder.
    """
    # Create the output directory if it doesn't already exist.
    try:
        os.makedirs(OUTPUT_DIR, exist_ok=True)
        print(f"Directory '{OUTPUT_DIR}' created or already exists.")
    except OSError as e:
        print(f"Error creating directory {OUTPUT_DIR}: {e}")
        return

    print(f"Generating {NUM_FILES} test case file(s)...")

    for i in range(1, NUM_FILES + 1):
        file_path = os.path.join(OUTPUT_DIR, f"{i}.in")

        try:
            # Generate two distinct numbers y and x such that 1 <= x < y <= MAX_VAL
            # We first generate y in the range [MIN_VAL + 1, MAX_VAL]
            # to ensure there is at least one possible value for x.
            y = random.randint(MIN_VAL + 1, MAX_VAL)

            # Then, we generate x in the range [MIN_VAL, y - 1].
            x = random.randint(MIN_VAL, y - 1)

            # Open the file and write the test case content.
            with open(file_path, 'w') as f:
                f.write("1\n")
                f.write(f"{x} {y}\n")

        except IOError as e:
            print(f"Error writing to file {file_path}: {e}")
            continue # Move to the next file if an error occurs

    print(f"\nSuccessfully generated {NUM_FILES} test case file(s) in the '{OUTPUT_DIR}' directory.")

if __name__ == "__main__":
    generate_test_cases()
