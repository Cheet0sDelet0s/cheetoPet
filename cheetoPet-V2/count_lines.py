from pathlib import Path

def count_lines(directory):
    total = 0
    file_count = 0

    for path in directory.rglob("*"):
        if path.is_file() and path.suffix in (".cpp", ".h"):
            try:
                with path.open("r", encoding="utf-8", errors="ignore") as f:
                    lines = sum(1 for _ in f)

                total += lines
                file_count += 1
                # print(f"{path}: {lines} lines")

            except OSError as e:
                print(f"Could not read {path}: {e}")

    print(f"\nFiles counted: {file_count}")
    print(f"Total lines: {total}")


if __name__ == "__main__":
    count_lines(Path(__file__).parent)