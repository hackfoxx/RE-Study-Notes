#include<stdio.h>
#include"test.h"
int main() {
	//printf("%d",test_naked_add(1, 5)); //裸函数实现两数相加
	//test_stack_overflow(); //栈溢出漏洞练习（覆盖返回地址）
	//读取部分PE头数据
	printHeader("..\\ipmsg.exe");
	return 0;
}