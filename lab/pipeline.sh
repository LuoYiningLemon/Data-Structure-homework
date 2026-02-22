#!/bin/bash

# ==============================================================================
# pipeline for airline test
# 作者：LinGW-u64
# 日期：2025-1-12
#
# 使用方法：
# 0. **使用前检查**: 不要在while(true)内放入任何cout(否则你就会得到一个饱满的result.txt和一个脸红红的助教), \\
#       同时注意修改你的flight-data.csv为相对路径, 否则在助教这里跑不了你的绝对地址.(qwq)
# 1. 将此脚本 (pipeline.sh) 放在包含所有项目文件夹的根目录。例如你的文件夹叫hajimi_2023114514, 那你ls后应该看到:
#    ```
#    pipeline.sh
#    hajimi_2023114514/
#    ```
#    其中hajimi_2023114514/经过ls之后应该有:
#    ```
#    CMakeLists.txt
#    input.txt
#    miniSTL/
#    Catch2/
#    project/
#    *other source files*
#    ```
# 2. 给脚本执行权限: chmod +x pipeline.sh
# 3. 运行脚本: ./pipeline.sh
#
# 脚本会在当前目录创建一个 result.txt 文件用于记录结果。
# ==============================================================================

set -uo pipefail
TIMEOUT_DURATION=0.15 # will be changed to 1 for final test.

RESULT_FILE="result.txt"
> "$RESULT_FILE"

echo "======================================================"
echo "开始自动化构建和测试流程..."
echo "日志将记录到文件: $RESULT_FILE"
echo "======================================================"

for dir in */; do
    [ -d "$dir" ] || continue
    (
        cd "$dir" || {
            echo "无法进入目录 $dir，已跳过。" >> "../$RESULT_FILE"
            exit 1
        }

        current_dir=${dir%/}
        echo "--- 正在处理目录: $current_dir ---"

        echo "  > 清理旧的构建目录..."
        rm -rf build

        echo "  > 开始构建项目..."
        if ! (cmake -B build && cmake --build build -j 8); then
            echo "  [!] 构建失败: $current_dir"
            echo "$current_dir, CE" >> "../$RESULT_FILE"
            exit 1 
        fi
        echo "  [✓] 构建成功: $current_dir"

        if [ ! -f "input.txt" ]; then
            echo "  [!] 未找到 input.txt: $current_dir"
            echo "$current_dir, no input." >> "../$RESULT_FILE" 
            exit 1 
        fi

        echo "******************************************************************" >> "../$RESULT_FILE"
        line1_content=$(sed -n '1p' input.txt)
        input1=$(echo "$line1_content" | sed -E \
            -e 's/<airport(_| )?1?[^>]*>/4/g' \
            -e 's/<time(_| )?1?[^>]*>/5\/5\/2017 10:00/g')
        echo "    - 执行测试 1，输入: $input1 (超时:${TIMEOUT_DURATION}s)"
        timeout "$TIMEOUT_DURATION" ./build/airplane <<< "$input1" >> "../$RESULT_FILE"

        line3_content=$(sed -n '3p' input.txt)
        input3=$(echo "$line3_content" | sed -E \
            -e 's/<airport[^>]*1>/48/g' \
            -e 's/<airport[^>]*2>/50/g')
        echo "    - 执行测试 3，输入: $input3 (超时:${TIMEOUT_DURATION}s)"
        timeout "$TIMEOUT_DURATION" ./build/airplane <<< "$input3" >> "../$RESULT_FILE"

        line4_content=$(sed -n '4p' input.txt)
        input4=$(echo "$line4_content" | sed -E \
            -e 's/<airport[^>]*1>/48/g' \
            -e 's/<airport[^>]*2>/50/g' \
            -e 's/<time[^>]*1>/5\/5\/2017 00:00/g' \
            -e 's/<time[^>]*2>/5\/9\/2017 23:59/g')

        echo "    - 执行测试 4，输入: $input4 (超时:${TIMEOUT_DURATION}s)"
        timeout "$TIMEOUT_DURATION" ./build/airplane <<< "$input4" >> "../$RESULT_FILE"
        echo "--- 目录 $current_dir 处理完成 ---"
        echo "$current_dir, OK" >> "../$RESULT_FILE"
        echo "**********************************************************" >> "../$RESULT_FILE"
        echo "$current_dir, OK"
        sleep 2
    )
done

echo "======================================================"
echo "所有目录处理完毕。"
echo "汇总报告已生成，请查看文件: $RESULT_FILE"
echo "======================================================"

