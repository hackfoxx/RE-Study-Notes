#pragma once
#include "test.h"
//裸函数练习
__declspec(naked) int test_naked_add(int, int) {
	__asm {
		//保留栈底
		push ebp
		mov ebp, esp
		//提升堆栈
		sub esp, 0x40
		//保留现场
		push ebx
		push esi
		push edi
		//填充缓冲区
		mov eax, 0xCCCCCCCC
		mov ecx, 0x10
		lea edi, dword ptr[ebp - 0x40]
		rep stosd
		//逻辑代码
		mov eax, dword ptr[ebp + 8]
		add eax, dword ptr[ebp + 0xC]
		//恢复现场
		pop edi
		pop esi
		pop ebx
		//降低堆栈
		mov esp, ebp
		//恢复栈底
		pop ebp
		ret
	}
}

//栈溢出漏洞练习
void print_hello() {
	printf("Hello!\n");
	getchar();
}
int test_stack_overflow() {
	int arr[5] = { 0 };
	arr[6] = (int)print_hello;
	return 0;
}

int printHeader(const char* filePath) {
	printf("==============%s==============\n\n\n\n", filePath);
	//打开文件
	FILE* file = fopen(filePath, "rb");
	if (!file) {
		printf("failed to open file: %s\n", filePath);
		return -1;
	}
	//----------------读取DOS_HEADER--------------
	//开辟内存空间
	char* DOS_HEADER_BUFF = (char*)malloc(sizeof(DOS_HEADER));
	if (!DOS_HEADER_BUFF) {
		return -2;
	}
	//格式化内存空间
	memset(DOS_HEADER_BUFF, 0, sizeof(DOS_HEADER));
	//读文件到内存
	fread(DOS_HEADER_BUFF, sizeof(DOS_HEADER), 1, file);
	//DOS_HEADER结构体指针指向内存空间
	DOS_HEADER* dosHeader = (DOS_HEADER*)DOS_HEADER_BUFF;
	dosHeader->print();
	//--------------读取NT_HEADER-----------------
	fseek(file, dosHeader->lfanew, SEEK_SET);
	char* NT_HEADER_BUFF = (char*)malloc(sizeof(NT_HEADERS));
	if (!NT_HEADER_BUFF) {
		return -3;
	}
	memset(NT_HEADER_BUFF, 0, sizeof(NT_HEADERS));
	fread(NT_HEADER_BUFF, sizeof(NT_HEADERS), 1, file);
	NT_HEADERS* ntHeader = (NT_HEADERS*)NT_HEADER_BUFF;
	ntHeader->print();
	free(DOS_HEADER_BUFF);
	DOS_HEADER_BUFF = NULL;
	free(NT_HEADER_BUFF);
	NT_HEADER_BUFF = NULL;
	fclose(file);
	return 0;
}