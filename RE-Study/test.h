#pragma once
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
//裸函数练习
int test_naked_add(int, int);
//栈溢出漏洞练习
int test_stack_overflow();
//PE结构-读取部分PE头
typedef char  BYTE;
typedef unsigned int DWORD;
typedef unsigned short WORD;
typedef struct DOS_HEADER {
	WORD magic;
	WORD cblp;
	WORD cp;
	WORD crlc;
	WORD cparhdr;
	WORD minalloc;
	WORD maxalloc;
	WORD ss;
	WORD sp;
	WORD csum;
	WORD ip;
	WORD cs;
	WORD lfarlc;
	WORD ovno;
	WORD res[4];
	WORD oemid;
	WORD oeminfo;
	WORD res2[10];
	DWORD lfanew;
	void print() {
		printf("\033[0m\033[1;31mmagic: %04x\033[0m\n", magic);
		printf("cblp: %04x\n", cblp);
		printf("cp: %04x\n", cp);
		printf("crlc: %04x\n", crlc);
		printf("cparhdr: %04x\n", cparhdr);
		printf("minalloc: %04x\n", minalloc);
		printf("maxalloc: %04x\n", maxalloc);
		printf("ss: %04x\n", ss);
		printf("sp: %04x\n", sp);
		printf("csum: %04x\n", csum);
		printf("ip: %04x\n", ip);
		printf("cs: %04x\n", cs);
		printf("lfarlc: %04x\n", lfarlc);
		printf("ovno: %04x\n", ovno);
		printf("res[4]: %04x %04x %04x %04x\n", res[0], res[1], res[2], res[3]);
		printf("oemid: %04x\n", oemid);
		printf("oeminfo: %04x\n", oeminfo);
		printf("res2[10]: %04x %04x %04x %04x %04x %04x %04x %04x %04x %04x\n", res2[0], res2[1], res2[2], res2[3], res2[4], res2[5], res2[6], res2[7], res2[8], res2[9]);
		printf("\033[0m\033[1;31mlfanew: %08x\033[0m\n\n\n", lfanew);
	}
};
struct NT_HEADERS {
	typedef struct FileHeader {
		WORD Machine;
		WORD NumberOfSections;
		DWORD TimeDateStamp;
		DWORD PointerToSymbolTable;
		DWORD NumberOfSymbols;
		WORD SizeOfOptionalHeader;
		WORD Characteristics;
	};
	typedef struct OptionalHeader {
		WORD Magic;
		BYTE MajorLinkerVersion;
		BYTE MinorLinkerVersion;
		DWORD SizeOfCode;
		DWORD SizeOfInitializedData;
		DWORD SizeOfUninitializedData;
		DWORD AddressOfEntryPoint;
		DWORD BaseOfCode;
		DWORD BaseOfData;
		DWORD ImageBase;
		DWORD SectionAlignment;
		DWORD FileAlignment;
		WORD MajorOperatingSystemVersion;
		WORD MinorOperatingSystemVersion;
		WORD MajorImageVersion;
		WORD MinorImageVersion;
		WORD MajorSubsystemVersion;
		WORD MinorSubsystemVersion;
		DWORD Win32VersionValue;
		DWORD SizeOfImage;
		DWORD SizeOfHeaders;
		DWORD CheckSum;
		WORD Subsystem;
		WORD DllCharacteristics;
		DWORD SizeOfStackReserve;
		DWORD SizeOfStackCommit;
		DWORD SizeOfHeapReserve;
		DWORD SizeOfHeapCommit;
		DWORD LoaderFlags;
		DWORD NumberOfRvaAndSizes;
	};
	DWORD Signature;
	FileHeader fileHeader;
	OptionalHeader optionalHeader;
	void print() {
		printf("Signature: %08x\n", Signature);
		printf("-------FILE_HEADER------\n");
		printf("\033[0m\033[1;31mMachine: %04x\033[0m\n", fileHeader.Machine);
		printf("\033[0m\033[1;31mNumberOfSections: %04x\033[0m\n", fileHeader.NumberOfSections);
		printf("TimeDateStamp: %08x\n", fileHeader.TimeDateStamp);
		printf("PointerToSymbolTable: %08x\n", fileHeader.PointerToSymbolTable);
		printf("NumberOfSymbols: %08x\n", fileHeader.NumberOfSymbols);
		printf("\033[0m\033[1;31mSizeOfOptionalHeader: %04x\033[0m\n", fileHeader.SizeOfOptionalHeader);
		printf("Characteristics: %04x\n\n\n", fileHeader.Characteristics);
		printf("-------OPTIONAL_HEADER------\n");
		printf("\033[0m\033[1;31mMagic: %04x\033[0m\n", optionalHeader.Magic);
		printf("MajorLinkerVersion: %01x\n", optionalHeader.MajorLinkerVersion);
		printf("MinorLinkerVersion: %01x\n", optionalHeader.MinorLinkerVersion);
		printf("SizeOfCode: %08x\n", optionalHeader.SizeOfCode);
		printf("SizeOfInitializedData: %08x\n", optionalHeader.SizeOfInitializedData);
		printf("SizeOfUninitializedData: %08x\n", optionalHeader.SizeOfUninitializedData);
		printf("\033[0m\033[1;31mAddressOfEntryPoint: %08x\033[0m\n", optionalHeader.AddressOfEntryPoint);
		printf("BaseOfCode: %08x\n", optionalHeader.BaseOfCode);
		printf("BaseOfData: %08x\n", optionalHeader.BaseOfData);
		printf("\033[0m\033[1;31mImageBase: %08x\033[0m\n", optionalHeader.ImageBase);
		printf("\033[0m\033[1;31mSectionAlignment: %08x\033[0m\n", optionalHeader.SectionAlignment);
		printf("\033[0m\033[1;31mFileAlignment: %08x\033[0m\n", optionalHeader.FileAlignment);
		printf("MajorOperatingSystemVersion: %04x\n", optionalHeader.MajorOperatingSystemVersion);
		printf("MinorOperatingSystemVersion: %04x\n", optionalHeader.MinorOperatingSystemVersion);
		printf("MajorImageVersion: %04x\n", optionalHeader.MajorImageVersion);
		printf("MinorImageVersion: %04x\n", optionalHeader.MinorImageVersion);
		printf("MajorSubsystemVersion: %04x\n", optionalHeader.MajorSubsystemVersion);
		printf("MinorSubsystemVersion: %04x\n", optionalHeader.MinorSubsystemVersion);
		printf("Win32VersionValue: %08x\n", optionalHeader.Win32VersionValue);
		printf("\033[0m\033[1;31mSizeOfImage: %08x\033[0m\n", optionalHeader.SizeOfImage);
		printf("\033[0m\033[1;31mSizeOfHeaders: %08x\033[0m\n", optionalHeader.SizeOfHeaders);
		printf("CheckSum: %08x\n", optionalHeader.CheckSum);
		printf("Subsystem: %04x\n", optionalHeader.Subsystem);
		printf("DllCharacteristics: %04x\n", optionalHeader.DllCharacteristics);
		printf("SizeOfStackReserve: %08x\n", optionalHeader.SizeOfStackReserve);
		printf("SizeOfStackCommit: %08x\n", optionalHeader.SizeOfStackCommit);
		printf("SizeOfHeapReserve: %08x\n", optionalHeader.SizeOfHeapReserve);
		printf("SizeOfHeapCommit: %08x\n", optionalHeader.SizeOfHeapCommit);
		printf("LoaderFlags: %08x\n", optionalHeader.LoaderFlags);
		printf("NumberOfRvaAndSizes: %08x\n", optionalHeader.NumberOfRvaAndSizes);
	}
};
int printHeader(const char* fileName);