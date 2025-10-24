#pragma once

// LLG-RE Parameter Analyzer Header - NO STUBS!
// Based on L0W LΛTENCY GΛM1NG research and REAL LLG-RE techniques

#include <windows.h>

// IOCTL codes for LLG-RE parameter analysis
#define IOCTL_FIND_PARAMETER_WITHOUT_SYMBOLS CTL_CODE(FILE_DEVICE_UNKNOWN, 0x2000, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_SEARCH_PARAMETER_VALUE_LLGRE CTL_CODE(FILE_DEVICE_UNKNOWN, 0x2001, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_READ_KERNEL_STRUCTURE_LLGRE CTL_CODE(FILE_DEVICE_UNKNOWN, 0x2002, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_WRITE_KERNEL_STRUCTURE_LLGRE CTL_CODE(FILE_DEVICE_UNKNOWN, 0x2003, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_ANALYZE_MODULE_MEMORY_LLGRE CTL_CODE(FILE_DEVICE_UNKNOWN, 0x2004, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_GET_MODULE_BASE_ADDRESS CTL_CODE(FILE_DEVICE_UNKNOWN, 0x2005, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_DUMP_MODULE_MEMORY CTL_CODE(FILE_DEVICE_UNKNOWN, 0x2006, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_FIND_PARAMETER_BY_VALUE CTL_CODE(FILE_DEVICE_UNKNOWN, 0x2007, METHOD_BUFFERED, FILE_ANY_ACCESS)

// Data structures for LLG-RE parameter analysis
typedef struct _LLGRE_PARAMETER_SEARCH_DATA {
    WCHAR ModuleName[256];
    WCHAR ParameterName[256];
    ULONG64 BaseAddress;
    ULONG64 EndAddress;
    ULONG64 ParameterOffset;
    ULONG ParameterType; // 0=DWORD, 1=QWORD, 2=STRING, 3=MULTI_STRING, 4=BINARY
    ULONG64 ParameterValue;
    BOOLEAN Found;
} LLGRE_PARAMETER_SEARCH_DATA, *PLLGRE_PARAMETER_SEARCH_DATA;

typedef struct _LLGRE_VALUE_SEARCH_DATA {
    ULONG64 BaseAddress;
    ULONG64 EndAddress;
    ULONG SearchValue;
    ULONG ValueType; // 0=DWORD, 1=QWORD, 2=BYTE, 3=WORD, 4=UNICODE, 5=ASCII
    ULONG64 FoundAddresses[1000]; // Max 1000 results
    ULONG FoundCount;
    BOOLEAN SearchCompleted;
} LLGRE_VALUE_SEARCH_DATA, *PLLGRE_VALUE_SEARCH_DATA;

typedef struct _LLGRE_STRUCTURE_ACCESS_DATA {
    ULONG64 BaseAddress;
    ULONG Offset;
    ULONG DataType; // 0=DWORD, 1=QWORD, 2=STRING, 3=MULTI_STRING, 4=BINARY
    ULONG64 Value;
    PVOID Buffer;
    ULONG BufferSize;
    BOOLEAN ReadOnly;
} LLGRE_STRUCTURE_ACCESS_DATA, *PLLGRE_STRUCTURE_ACCESS_DATA;

typedef struct _LLGRE_MODULE_ANALYSIS_DATA {
    WCHAR ModuleName[256];
    ULONG64 BaseAddress;
    ULONG64 EndAddress;
    ULONG64 MemorySize;
    PVOID MemoryBuffer;
    ULONG BufferSize;
    BOOLEAN AnalysisCompleted;
} LLGRE_MODULE_ANALYSIS_DATA, *PLLGRE_MODULE_ANALYSIS_DATA;

typedef struct _LLGRE_MODULE_BASE_DATA {
    WCHAR ModuleName[256];
    ULONG64 BaseAddress;
    ULONG64 EndAddress;
    ULONG64 MemorySize;
    BOOLEAN Found;
} LLGRE_MODULE_BASE_DATA, *PLLGRE_MODULE_BASE_DATA;

typedef struct _LLGRE_MEMORY_DUMP_DATA {
    ULONG64 BaseAddress;
    ULONG64 EndAddress;
    ULONG64 MemorySize;
    PVOID MemoryBuffer;
    ULONG BufferSize;
    BOOLEAN DumpCompleted;
} LLGRE_MEMORY_DUMP_DATA, *PLLGRE_MEMORY_DUMP_DATA;

typedef struct _LLGRE_PARAMETER_BY_VALUE_DATA {
    ULONG64 BaseAddress;
    ULONG64 EndAddress;
    ULONG SearchValue;
    ULONG ValueType;
    ULONG64 FoundAddresses[1000];
    ULONG FoundCount;
    ULONG64 ParameterOffsets[1000];
    ULONG ParameterCount;
    BOOLEAN SearchCompleted;
} LLGRE_PARAMETER_BY_VALUE_DATA, *PLLGRE_PARAMETER_BY_VALUE_DATA;

#ifdef __cplusplus
extern "C" {
#endif

// Main LLG-RE functions
__declspec(dllexport) bool ApplyAllLLGRETechniques();

// Individual LLG-RE functions
__declspec(dllexport) bool FindParameterWithoutSymbolsLLGRE(const wchar_t* moduleName, const wchar_t* parameterName);
__declspec(dllexport) bool SearchParameterValueLLGRE(ULONG64 baseAddress, ULONG64 endAddress, ULONG searchValue, ULONG valueType);
__declspec(dllexport) bool ReadKernelStructureLLGRE(ULONG64 baseAddress, ULONG offset, ULONG dataType, ULONG64* value);
__declspec(dllexport) bool WriteKernelStructureLLGRE(ULONG64 baseAddress, ULONG offset, ULONG dataType, ULONG64 value);
__declspec(dllexport) bool AnalyzeModuleMemoryLLGRE(const wchar_t* moduleName);
__declspec(dllexport) bool GetModuleBaseAddressLLGRE(const wchar_t* moduleName, ULONG64* baseAddress, ULONG64* endAddress);
__declspec(dllexport) bool DumpModuleMemoryLLGRE(ULONG64 baseAddress, ULONG64 endAddress);
__declspec(dllexport) bool FindParameterByValueLLGRE(ULONG64 baseAddress, ULONG64 endAddress, ULONG searchValue, ULONG valueType);

#ifdef __cplusplus
}
#endif

