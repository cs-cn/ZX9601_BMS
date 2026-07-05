# merge_bins_final_v4.py
import argparse
import os
import sys

# 定义目标大小
A_BIN_TARGET_SIZE = 4096     # 4KB
B_BIN_MAX_SIZE = 123 * 1024  # 124KB (124 * 1024 = 126976 bytes)
# C_BIN 总大小 = A_BIN_TARGET_SIZE + len(b.bin)，是动态的

def merge_bin_files(file_a, file_b, output_file):
    """
    将 file_a 填充到 4KB，然后将 file_b 的实际内容（不超过 124KB）追加到其后，生成 output_file。
    - file_a 填充到 4KB (0x000-0xFFF)，不足则用 0x00 填充。
    - file_b 的内容（实际大小，且 <= 124KB）追加到 4KB 之后，不进行填充。
    - 输出文件 c.bin 大小 = 4KB + len(file_b)。
    - 如果 output_file 已存在，将先被删除。
    """
    try:
        # 检查输入文件是否存在
        if not os.path.isfile(file_a):
            raise FileNotFoundError(f"Input file not found: {file_a}")
        if not os.path.isfile(file_b):
            raise FileNotFoundError(f"Input file not found: {file_b}")

        # 获取输入文件大小
        a_bin_size = os.path.getsize(file_a)
        b_bin_size = os.path.getsize(file_b)

        # --- 严格的大小检查 ---
        if a_bin_size > A_BIN_TARGET_SIZE:
            raise ValueError(f"{file_a} size ({a_bin_size} bytes) exceeds the allocated 4KB ({A_BIN_TARGET_SIZE} bytes).")
        if b_bin_size > B_BIN_MAX_SIZE:
            raise ValueError(f"{file_b} size ({b_bin_size} bytes) exceeds the maximum allowed 124KB ({B_BIN_MAX_SIZE} bytes).")

        # --- 新增：检查并删除已存在的输出文件 ---
        if os.path.exists(output_file):
            # 先检查是否为文件（而非目录）
            if os.path.isfile(output_file):
                os.remove(output_file)
                # print(f"Existing output file '{output_file}' has been deleted.")
            else:
                # 如果路径存在但不是文件（例如是目录），报错
                raise OSError(f"Output path '{output_file}' exists but is not a file. Cannot proceed.")

        # 确保输出文件的目录存在
        output_dir = os.path.dirname(output_file)
        if output_dir and not os.path.exists(output_dir):
            os.makedirs(output_dir)
            print(f"Created directory: {output_dir}")

        with open(file_a, 'rb') as fa, open(file_b, 'rb') as fb, open(output_file, 'wb') as fc:
            # --- 第一步：处理 a.bin (占据 0 - 4095 字节) ---
            print(f"Processing {file_a} (Size: {a_bin_size} bytes) for first 4KB:")

            # 读取整个 a.bin
            content_a = fa.read()
            fc.write(content_a)
            # print(f"  Wrote {len(content_a)} bytes from {file_a}")

            # 如果 a.bin 小于 4KB，用 0x00 填充到 4KB
            padding_a = A_BIN_TARGET_SIZE - a_bin_size
            if padding_a > 0:
                fc.write(b'\x00' * padding_a)
                # print(f"  Added {padding_a} bytes of 0x00 padding to fill first 4KB")
            else:
                # print(f"  {file_a} exactly 4KB, no padding needed.")
                pass

            # --- 第二步：处理 b.bin (从 4096 字节开始，只写实际内容) ---
            print(f"Appending {file_b} (Size: {b_bin_size} bytes, <= 124KB) starting at offset {A_BIN_TARGET_SIZE}:")
            content_b = fb.read()
            fc.write(content_b)
            print(f"  Wrote {len(content_b)} bytes from {file_b}")

        # 计算最终文件大小
        final_size = A_BIN_TARGET_SIZE + b_bin_size
        # print(f"Successfully merged and padded {file_a} and appended {file_b} into {output_file}")
        print(f"Total size of {output_file}: {final_size} bytes ({final_size / 1024:.1f} KB)")
        print(f"  - Layout: [0x000-0xFFF] = {file_a} (padded to 4KB)")
        print(f"  - Layout: [0x1000 onwards] = {file_b} (actual size, no padding)")

    except FileNotFoundError as e:
        print(f"Error: File not found - {e}", file=sys.stderr)
        return False
    except PermissionError as e:
        print(f"Error: Permission denied - {e}", file=sys.stderr)
        return False
    except ValueError as e:
        print(f"Error: Invalid input - {e}", file=sys.stderr)
        return False
    except OSError as e:
        print(f"Error: OS error occurred - {e}", file=sys.stderr)
        return False
    except Exception as e:
        print(f"An unexpected error occurred: {e}", file=sys.stderr)
        return False

    return True

def main():
    # 创建参数解析器
    parser = argparse.ArgumentParser(
        description=f"""
Merge two binary files with strict limits and overwrite control:
  - Input file A is padded with 0x00 to exactly {A_BIN_TARGET_SIZE} bytes (4KB) if smaller.
  - Input file B is appended in its entirety (actual size) starting at offset {A_BIN_TARGET_SIZE}.
  - The size of input file B must not exceed {B_BIN_MAX_SIZE} bytes ({B_BIN_MAX_SIZE / 1024:.0f}KB).
  - The output file size is {A_BIN_TARGET_SIZE} + size_of_file_B.
  - If the output file already exists, it will be deleted before creation.
  - Layout: [0-{A_BIN_TARGET_SIZE-1}]: File A (padded to 4KB), [{A_BIN_TARGET_SIZE}-end]: File B (raw data).
""",
        formatter_class=argparse.RawDescriptionHelpFormatter,
        epilog="""
Examples:
  python merge_bins_final_v4.py a.bin b.bin c.bin
  python merge_bins_final_v4.py "C:\\firmware\\boot.bin" "C:\\data\\payload.bin" "C:\\output\\image.bin"
  python merge_bins_final_v4.py ./src/partition.bin ./dist/app.bin ./final/image.bin
        """
    )

    parser.add_argument('file_a', type=str, help=f'Path to the first input binary file (will be padded to {A_BIN_TARGET_SIZE} bytes / 4KB)')
    parser.add_argument('file_b', type=str, help=f'Path to the second input binary file (appended as-is, max size: {B_BIN_MAX_SIZE} bytes / {B_BIN_MAX_SIZE / 1024:.0f}KB)')
    parser.add_argument('output_file', type=str, help='Path to the output merged binary file (will be overwritten if exists)')

    args = parser.parse_args()
    success = merge_bin_files(args.file_a, args.file_b, args.output_file)
    sys.exit(0 if success else 1)

if __name__ == "__main__":
    main()
