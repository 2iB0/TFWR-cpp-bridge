# TFWR C++ Bridge

用 C++ 编写《TheFarmerWasReplaced》游戏逻辑，自动翻译成游戏可执行的代码。

## 这是什么

本项目让你在本地用 C++ 写逻辑，通过翻译器自动转换成游戏代码并写入存档。

## 工作流程

logic.cpp（你写的C++） -> translator.exe 翻译 -> 游戏存档脚本 -> 无人机执行

## 支持语法

- while (true) { }  转成  while True:
- if (条件) { }  转成  if 条件:
- for (int i=0;i<N;i++) { }  转成  for i in range(N):
- 大括号 { }  自动转成 Python 缩进

暂不支持：else、带条件的while、变量赋值、复杂表达式。

## 快速开始

### 1. 编译（需要 MinGW）

g++ translator.cpp -o translator.exe

### 2. 配置 config.txt

save = Save0
file = 草.py

save 是 Saves 目录下的存档文件夹名，file 是游戏里代码窗口的名字。

### 3. 在 logic.cpp 里写 C++ 逻辑

### 4. 翻译并运行

.\\translator.exe

看到 OK! 字样后，开游戏加载存档即可。

## 注意事项

- 运行前必须关闭游戏，否则存档被锁定写入失败
- 退出游戏前先在游戏内停止脚本
- 存档路径：%USERPROFILE%\\AppData\\LocalLow\\TheFarmerWasReplaced\\TheFarmerWasReplaced\\Saves\\存档名\\脚本名.py

## 常见问题

Q: 提示 Error code: 5
A: 存档文件夹名不对，改 config.txt 里的 save。

Q: 提示 Error code: 32
A: 文件被游戏占用，关闭游戏再运行。

Q: 游戏里看不到新代码
A: 顺序必须是 关游戏 -> 运行翻译器 -> 开游戏。

## License

MIT