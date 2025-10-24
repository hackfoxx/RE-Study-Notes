#include <stdio.h>
//Âãº¯ÊıÁ·Ï°
__declspec(naked) int test_naked_add(int, int) {
	__asm {
		//±£ÁôÕ»µ×
		push ebp
		mov ebp, esp
		//ÌáÉı¶ÑÕ»
		sub esp, 0x40
		//±£ÁôÏÖ³¡
		push ebx
		push esi
		push edi
		//Ìî³ä»º³åÇø
		mov eax, 0xCCCCCCCC
		mov ecx, 0x10
		lea edi, dword ptr[ebp - 0x40]
		rep stosd
		//Âß¼­´úÂë
		mov eax, dword ptr[ebp + 8]
		add eax, dword ptr[ebp + 0xC]
		//»Ö¸´ÏÖ³¡
		pop edi
		pop esi
		pop ebx
		//½µµÍ¶ÑÕ»
		mov esp, ebp
		//»Ö¸´Õ»µ×
		pop ebp
		ret
	}
}

//Õ»Òç³öÂ©¶´Á·Ï°
void print_hello() {
	printf("Hello!\n");
	getchar();
}
int test_stack_overflow() {
	int arr[5] = { 0 };
	arr[6] = (int)print_hello;
	return 0;
}