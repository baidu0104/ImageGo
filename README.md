# ImageGo - 图片处理工坊

ImageGo 是一个基于 Qt/C++ 开发的轻量级桌面图片处理工具，旨在提供简单高效的图片编辑体验。

## ✨ 功能特性

*   **多格式支持**：
    *   支持打开和保存常见的图片格式（PNG, JPG, BMP, TIFF 等）。
    *   自动处理透明通道（Alpha Channel）。
*   **智能调整大小**：
    *   支持自定义宽度调整。
    *   自动保持原始长宽比。
    *   采用平滑插值算法（SmoothTransformation），确保缩放后的画质清晰。
*   **交互式裁剪**：
    *   可视化的裁剪框操作。
    *   支持拖拽调整裁剪区域。
    *   精确的裁剪确认与取消流程。
*   **视图控制**：
    *   支持图片无限级放大与缩小。
    *   一键恢复 1:1 原始比例显示。
    *   提供实时的尺寸与缩放比例状态栏显示。

## 🛠️ 开发环境

*   **编程语言**：C++17
*   **GUI 框架**：Qt 5 (兼容 Qt 6) / Qt Widgets
*   **构建系统**：qmake

## 🚀 构建与运行

### 使用 Qt Creator
1. 打开 `ImageGo.pro` 文件。
2. 配置构建套件（Kit）。
3. 点击 **运行 (Run)** 或按 `Ctrl+R`。

### 使用命令行
```bash
mkdir build
cd build
qmake ../ImageGo.pro
make  # Windows 下通常是 nmake 或 mingw32-make
./release/ImageGo
```

## 📂 项目结构

```
ImageGo/
├── src/
│   ├── main.cpp            # 程序入口
│   ├── mainwindow.cpp      # 主窗口逻辑
│   ├── canvas/
│   │   ├── imagecanvas.cpp # 画布与渲染逻辑
│   │   └── cropitem.cpp    # 裁剪框实现
│   └── ...
├── ImageGo.pro             # qmake 项目文件
└── README.md               # 项目说明文档
```

## 📝 待办事项 / 计划
- [ ] 添加图片旋转与翻转功能
- [ ] 增加滤镜效果（灰度、模糊等）
- [ ] 优化裁剪框的交互体验（增加手柄控制）
