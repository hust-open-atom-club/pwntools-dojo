在二进制安全分析中，理解 ELF 文件的节区（Section）布局至关重要。`.text` 节区存储着程序的可执行代码，定位该节区的起始地址是许多漏洞利用的前提条件。

本关卡要求你使用 `pwntools` 的节区分析功能，通过 `elf.get_section_by_name('.text')` 找到目标程序中 `.text` 节区的起始地址，并将该地址提交给程序来触发 `print_flag()`。
