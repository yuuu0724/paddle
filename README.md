# 基于 RK3588 的字符识别

本项目基于鲁班猫官方移植的代码进行开发和修改。

- **源码仓库**：[LubanCat AI Manual Code](https://github.com/LubanCat/lubancat_ai_manual_code)  
- **硬件平台**：RK3588-鲁班猫5  
- **PaddleOCR 版本**：PP-OCRv5  
- **修改说明**：删除了不必要的例程，对 PP-OCRv5 的 C++ 例程进行了优化和修改。

---

## 使用说明

1. **准备图片**  
   将待识别的图片拷贝到 `image` 文件夹中。

2. **编译程序**  

   ```
   cd /home/cat/duan/paddle/ppocrv5/cpp
   ./build-linux.sh
   ```

3. 运行识别

   ```
   cd build
   ./zifu ../image/01.png
   ```

   程序运行后将打印识别的字符，并将结果保存到 `output/output.txt` 文件中。