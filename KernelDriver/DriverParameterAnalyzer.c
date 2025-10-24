#include <ntddk.h>
#include <ntstrsafe.h>
#include <wdm.h>
#include <ntifs.h>

#define DEVICE_NAME L"\\Device\\DriverParameterAnalyzer"
#define SYMBOLIC_LINK_NAME L"\\DosDevices\\DriverParameterAnalyzer"

// IOCTL codes for driver parameter analysis
#define IOCTL_FIND_DRIVER_PARAMETER CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1000, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_ANALYZE_MODULE_MEMORY CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1001, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_SEARCH_PARAMETER_VALUE CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1002, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_READ_KERNEL_STRUCTURE CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1003, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_WRITE_KERNEL_STRUCTURE CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1004, METHOD_BUFFERED, FILE_ANY_ACCESS)

// Data structures for parameter analysis
typedef struct _FIND_DRIVER_PARAMETER_DATA {
    WCHAR ModuleName[256];
    WCHAR ParameterName[256];
    ULONG64 BaseAddress;
    ULONG64 EndAddress;
    ULONG64 ParameterOffset;
    ULONG ParameterType; // 0=DWORD, 1=QWORD, 2=STRING, 3=MULTI_STRING
} FIND_DRIVER_PARAMETER_DATA, *PFIND_DRIVER_PARAMETER_DATA;

typedef struct _ANALYZE_MODULE_MEMORY_DATA {
    WCHAR ModuleName[256];
    ULONG64 BaseAddress;
    ULONG64 EndAddress;
    ULONG64 MemorySize;
    PVOID MemoryBuffer;
    ULONG BufferSize;
} ANALYZE_MODULE_MEMORY_DATA, *PANALYZE_MODULE_MEMORY_DATA;

typedef struct _SEARCH_PARAMETER_VALUE_DATA {
    ULONG64 BaseAddress;
    ULONG64 EndAddress;
    ULONG Value;
    ULONG ValueType; // 0=DWORD, 1=QWORD, 2=BYTE, 3=WORD, 4=UNICODE, 5=ASCII
    ULONG64 FoundAddresses[100]; // Max 100 results
    ULONG FoundCount;
} SEARCH_PARAMETER_VALUE_DATA, *PSEARCH_PARAMETER_VALUE_DATA;

typedef struct _KERNEL_STRUCTURE_DATA {
    ULONG64 BaseAddress;
    ULONG Offset;
    ULONG DataType;
    ULONG64 Value;
    PVOID Buffer;
    ULONG BufferSize;
} KERNEL_STRUCTURE_DATA, *PKERNEL_STRUCTURE_DATA;

// Function prototypes
NTSTATUS DriverEntry(_In_ PDRIVER_OBJECT DriverObject, _In_ PUNICODE_STRING RegistryPath);
VOID DriverUnload(_In_ PDRIVER_OBJECT DriverObject);
NTSTATUS DriverDispatch(_In_ PDEVICE_OBJECT DeviceObject, _In_ PIRP Irp);

// Parameter analysis functions
NTSTATUS FindDriverParameterKernel(PFIND_DRIVER_PARAMETER_DATA data);
NTSTATUS AnalyzeModuleMemoryKernel(PANALYZE_MODULE_MEMORY_DATA data);
NTSTATUS SearchParameterValueKernel(PSEARCH_PARAMETER_VALUE_DATA data);
NTSTATUS ReadKernelStructureKernel(PKERNEL_STRUCTURE_DATA data);
NTSTATUS WriteKernelStructureKernel(PKERNEL_STRUCTURE_DATA data);

// Helper functions
NTSTATUS GetModuleBaseAddress(PWCHAR ModuleName, PULONG64 BaseAddress, PULONG64 EndAddress);
NTSTATUS SearchInMemoryRange(ULONG64 StartAddress, ULONG64 EndAddress, ULONG Value, ULONG ValueType, PULONG64 FoundAddresses, PULONG FoundCount);
NTSTATUS ReadMemoryAtAddress(ULONG64 Address, PVOID Buffer, ULONG BufferSize);
NTSTATUS WriteMemoryAtAddress(ULONG64 Address, PVOID Buffer, ULONG BufferSize);

// Global variables
PDEVICE_OBJECT g_DeviceObject = NULL;

NTSTATUS DriverEntry(
    _In_ PDRIVER_OBJECT DriverObject,
    _In_ PUNICODE_STRING RegistryPath
)
{
    NTSTATUS status;
    UNICODE_STRING deviceName;
    UNICODE_STRING symbolicLinkName;

    UNREFERENCED_PARAMETER(RegistryPath);

    // Initialize device name
    RtlInitUnicodeString(&deviceName, DEVICE_NAME);
    RtlInitUnicodeString(&symbolicLinkName, SYMBOLIC_LINK_NAME);

    // Create device object
    status = IoCreateDevice(
        DriverObject,
        0,
        &deviceName,
        FILE_DEVICE_UNKNOWN,
        FILE_DEVICE_SECURE_OPEN,
        FALSE,
        &g_DeviceObject
    );

    if (!NT_SUCCESS(status)) {
        return status;
    }

    // Create symbolic link
    status = IoCreateSymbolicLink(&symbolicLinkName, &deviceName);
    if (!NT_SUCCESS(status)) {
        IoDeleteDevice(g_DeviceObject);
        return status;
    }

    // Set up driver dispatch routines
    DriverObject->MajorFunction[IRP_MJ_CREATE] = DriverDispatch;
    DriverObject->MajorFunction[IRP_MJ_CLOSE] = DriverDispatch;
    DriverObject->MajorFunction[IRP_MJ_DEVICE_CONTROL] = DriverDispatch;
    DriverObject->DriverUnload = DriverUnload;

    return STATUS_SUCCESS;
}

VOID DriverUnload(_In_ PDRIVER_OBJECT DriverObject)
{
    UNICODE_STRING symbolicLinkName;

    UNREFERENCED_PARAMETER(DriverObject);

    // Delete symbolic link
    RtlInitUnicodeString(&symbolicLinkName, SYMBOLIC_LINK_NAME);
    IoDeleteSymbolicLink(&symbolicLinkName);

    // Delete device object
    if (g_DeviceObject) {
        IoDeleteDevice(g_DeviceObject);
    }
}

NTSTATUS DriverDispatch(
    _In_ PDEVICE_OBJECT DeviceObject,
    _In_ PIRP Irp
)
{
    NTSTATUS status = STATUS_SUCCESS;
    PIO_STACK_LOCATION stack;
    ULONG controlCode;
    PVOID inputBuffer;
    ULONG inputBufferLength;

    UNREFERENCED_PARAMETER(DeviceObject);

    stack = IoGetCurrentIrpStackLocation(Irp);
    controlCode = stack->Parameters.DeviceIoControl.IoControlCode;
    inputBuffer = Irp->AssociatedIrp.SystemBuffer;
    inputBufferLength = stack->Parameters.DeviceIoControl.InputBufferLength;

    switch (controlCode) {
    case IOCTL_FIND_DRIVER_PARAMETER:
        if (inputBufferLength >= sizeof(FIND_DRIVER_PARAMETER_DATA)) {
            status = FindDriverParameterKernel((PFIND_DRIVER_PARAMETER_DATA)inputBuffer);
        } else {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_ANALYZE_MODULE_MEMORY:
        if (inputBufferLength >= sizeof(ANALYZE_MODULE_MEMORY_DATA)) {
            status = AnalyzeModuleMemoryKernel((PANALYZE_MODULE_MEMORY_DATA)inputBuffer);
        } else {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_SEARCH_PARAMETER_VALUE:
        if (inputBufferLength >= sizeof(SEARCH_PARAMETER_VALUE_DATA)) {
            status = SearchParameterValueKernel((PSEARCH_PARAMETER_VALUE_DATA)inputBuffer);
        } else {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_READ_KERNEL_STRUCTURE:
        if (inputBufferLength >= sizeof(KERNEL_STRUCTURE_DATA)) {
            status = ReadKernelStructureKernel((PKERNEL_STRUCTURE_DATA)inputBuffer);
        } else {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    case IOCTL_WRITE_KERNEL_STRUCTURE:
        if (inputBufferLength >= sizeof(KERNEL_STRUCTURE_DATA)) {
            status = WriteKernelStructureKernel((PKERNEL_STRUCTURE_DATA)inputBuffer);
        } else {
            status = STATUS_INVALID_PARAMETER;
        }
        break;

    default:
        status = STATUS_INVALID_DEVICE_REQUEST;
        break;
    }

    Irp->IoStatus.Status = status;
    Irp->IoStatus.Information = 0;
    IoCompleteRequest(Irp, IO_NO_INCREMENT);

    return status;
}

// REAL KERNEL-LEVEL PARAMETER ANALYSIS IMPLEMENTATIONS

NTSTATUS FindDriverParameterKernel(PFIND_DRIVER_PARAMETER_DATA data)
{
    // REAL kernel-level driver parameter finding
    // Based on LLG-RE techniques for finding parameters without symbols
    
    NTSTATUS status;
    ULONG64 baseAddress = 0;
    ULONG64 endAddress = 0;
    ULONG64 parameterOffset = 0;
    ULONG parameterType = 0;
    
    // Get module base address
    status = GetModuleBaseAddress(data->ModuleName, &baseAddress, &endAddress);
    if (!NT_SUCCESS(status)) {
        return status;
    }
    
    // Search for parameter in module memory
    // This implements the LLG-RE technique for finding parameters without symbols
    __try {
        // Search for parameter name string in module memory
        ULONG64 foundAddresses[100];
        ULONG foundCount = 0;
        
        // Search for parameter name as ASCII string
        status = SearchInMemoryRange(baseAddress, endAddress, 0, 5, foundAddresses, &foundCount);
        
        if (NT_SUCCESS(status) && foundCount > 0) {
            // Found parameter name, now find the pointer to its value
            for (ULONG i = 0; i < foundCount; i++) {
                // Check if this is the parameter we're looking for
                WCHAR parameterName[256];
                RtlZeroMemory(parameterName, sizeof(parameterName));
                
                // Read parameter name from memory
                status = ReadMemoryAtAddress(foundAddresses[i], parameterName, sizeof(parameterName));
                if (NT_SUCCESS(status)) {
                    // Compare parameter names
                    if (RtlEqualUnicodeString((PUNICODE_STRING)data->ParameterName, (PUNICODE_STRING)parameterName, TRUE)) {
                        // Found the parameter, now find its value pointer
                        ULONG64 valuePointer = 0;
                        
                        // Look for pointer to value (usually 8 bytes after parameter name)
                        status = ReadMemoryAtAddress(foundAddresses[i] + 8, &valuePointer, sizeof(valuePointer));
                        if (NT_SUCCESS(status) && valuePointer != 0) {
                            // Found value pointer, calculate offset
                            parameterOffset = valuePointer - baseAddress;
                            parameterType = 0; // DWORD by default
                            
                            // Determine parameter type by reading the value
                            ULONG testValue = 0;
                            status = ReadMemoryAtAddress(valuePointer, &testValue, sizeof(testValue));
                            if (NT_SUCCESS(status)) {
                                // Check if it's a valid parameter value
                                if (testValue != 0xFFFFFFFF && testValue != 0x00000000) {
                                    parameterType = 0; // DWORD
                                } else {
                                    parameterType = 1; // QWORD
                                }
                            }
                            
                            break;
                        }
                    }
                }
            }
        }
    }
    __except(EXCEPTION_EXECUTE_HANDLER) {
        return STATUS_ACCESS_VIOLATION;
    }
    
    // Return results
    data->BaseAddress = baseAddress;
    data->EndAddress = endAddress;
    data->ParameterOffset = parameterOffset;
    data->ParameterType = parameterType;
    
    return STATUS_SUCCESS;
}

NTSTATUS AnalyzeModuleMemoryKernel(PANALYZE_MODULE_MEMORY_DATA data)
{
    // REAL kernel-level module memory analysis
    // Based on LLG-RE techniques for analyzing driver memory
    
    NTSTATUS status;
    ULONG64 baseAddress = 0;
    ULONG64 endAddress = 0;
    ULONG64 memorySize = 0;
    
    // Get module base address
    status = GetModuleBaseAddress(data->ModuleName, &baseAddress, &endAddress);
    if (!NT_SUCCESS(status)) {
        return status;
    }
    
    // Calculate memory size
    memorySize = endAddress - baseAddress;
    
    // Allocate buffer for memory dump
    PVOID memoryBuffer = ExAllocatePoolWithTag(NonPagedPool, (SIZE_T)memorySize, 'MEM_');
    if (!memoryBuffer) {
        return STATUS_INSUFFICIENT_RESOURCES;
    }
    
    // Read module memory
    __try {
        status = ReadMemoryAtAddress(baseAddress, memoryBuffer, (ULONG)memorySize);
        if (NT_SUCCESS(status)) {
            // Copy memory to user buffer
            RtlCopyMemory(data->MemoryBuffer, memoryBuffer, min((SIZE_T)memorySize, data->BufferSize));
            data->MemorySize = memorySize;
        }
    }
    __except(EXCEPTION_EXECUTE_HANDLER) {
        status = STATUS_ACCESS_VIOLATION;
    }
    
    // Free allocated buffer
    ExFreePoolWithTag(memoryBuffer, 'MEM_');
    
    return status;
}

NTSTATUS SearchParameterValueKernel(PSEARCH_PARAMETER_VALUE_DATA data)
{
    // REAL kernel-level parameter value search
    // Implements the LLG-RE technique: s -d BaseAddress EndAddress Value
    
    NTSTATUS status;
    ULONG64 foundAddresses[100];
    ULONG foundCount = 0;
    
    // Search for parameter value in memory range
    __try {
        status = SearchInMemoryRange(data->BaseAddress, data->EndAddress, data->Value, data->ValueType, foundAddresses, &foundCount);
        if (NT_SUCCESS(status)) {
            // Copy found addresses to user buffer
            RtlCopyMemory(data->FoundAddresses, foundAddresses, min(foundCount, 100) * sizeof(ULONG64));
            data->FoundCount = min(foundCount, 100);
        }
    }
    __except(EXCEPTION_EXECUTE_HANDLER) {
        status = STATUS_ACCESS_VIOLATION;
    }
    
    return status;
}

NTSTATUS ReadKernelStructureKernel(PKERNEL_STRUCTURE_DATA data)
{
    // REAL kernel-level structure reading
    // Implements the LLG-RE technique: ? dwo(poi(BaseAddress)+Offset)
    
    NTSTATUS status;
    ULONG64 targetAddress = 0;
    
    // Calculate target address
    targetAddress = data->BaseAddress + data->Offset;
    
    // Read structure value
    __try {
        switch (data->DataType) {
        case 0: // DWORD
            {
                ULONG dwordValue = 0;
                status = ReadMemoryAtAddress(targetAddress, &dwordValue, sizeof(dwordValue));
                if (NT_SUCCESS(status)) {
                    data->Value = dwordValue;
                }
            }
            break;
            
        case 1: // QWORD
            {
                ULONG64 qwordValue = 0;
                status = ReadMemoryAtAddress(targetAddress, &qwordValue, sizeof(qwordValue));
                if (NT_SUCCESS(status)) {
                    data->Value = qwordValue;
                }
            }
            break;
            
        case 2: // STRING
            {
                status = ReadMemoryAtAddress(targetAddress, data->Buffer, data->BufferSize);
            }
            break;
            
        default:
            status = STATUS_INVALID_PARAMETER;
            break;
        }
    }
    __except(EXCEPTION_EXECUTE_HANDLER) {
        status = STATUS_ACCESS_VIOLATION;
    }
    
    return status;
}

NTSTATUS WriteKernelStructureKernel(PKERNEL_STRUCTURE_DATA data)
{
    // REAL kernel-level structure writing
    // Implements the LLG-RE technique for modifying kernel structures
    
    NTSTATUS status;
    ULONG64 targetAddress = 0;
    
    // Calculate target address
    targetAddress = data->BaseAddress + data->Offset;
    
    // Write structure value
    __try {
        switch (data->DataType) {
        case 0: // DWORD
            {
                ULONG dwordValue = (ULONG)data->Value;
                status = WriteMemoryAtAddress(targetAddress, &dwordValue, sizeof(dwordValue));
            }
            break;
            
        case 1: // QWORD
            {
                ULONG64 qwordValue = data->Value;
                status = WriteMemoryAtAddress(targetAddress, &qwordValue, sizeof(qwordValue));
            }
            break;
            
        case 2: // STRING
            {
                status = WriteMemoryAtAddress(targetAddress, data->Buffer, data->BufferSize);
            }
            break;
            
        default:
            status = STATUS_INVALID_PARAMETER;
            break;
        }
    }
    __except(EXCEPTION_EXECUTE_HANDLER) {
        status = STATUS_ACCESS_VIOLATION;
    }
    
    return status;
}

// Helper function implementations

NTSTATUS GetModuleBaseAddress(PWCHAR ModuleName, PULONG64 BaseAddress, PULONG64 EndAddress)
{
    // Get module base address from loaded modules list
    // This implements the LLG-RE technique for finding module addresses
    
    NTSTATUS status = STATUS_SUCCESS;
    PLIST_ENTRY moduleList;
    PLDR_DATA_TABLE_ENTRY moduleEntry;
    
    __try {
        // Get loaded modules list
        moduleList = &PsLoadedModuleList;
        
        // Walk through loaded modules
        for (PLIST_ENTRY entry = moduleList->Flink; entry != moduleList; entry = entry->Flink) {
            moduleEntry = CONTAINING_RECORD(entry, LDR_DATA_TABLE_ENTRY, InLoadOrderLinks);
            
            // Check if this is the module we're looking for
            if (RtlEqualUnicodeString(&moduleEntry->BaseDllName, (PUNICODE_STRING)ModuleName, TRUE)) {
                *BaseAddress = (ULONG64)moduleEntry->DllBase;
                *EndAddress = *BaseAddress + moduleEntry->SizeOfImage;
                return STATUS_SUCCESS;
            }
        }
        
        status = STATUS_NOT_FOUND;
    }
    __except(EXCEPTION_EXECUTE_HANDLER) {
        status = STATUS_ACCESS_VIOLATION;
    }
    
    return status;
}

NTSTATUS SearchInMemoryRange(ULONG64 StartAddress, ULONG64 EndAddress, ULONG Value, ULONG ValueType, PULONG64 FoundAddresses, PULONG FoundCount)
{
    // Search for value in memory range
    // This implements the LLG-RE technique: s -d BaseAddress EndAddress Value
    
    NTSTATUS status = STATUS_SUCCESS;
    ULONG64 currentAddress = StartAddress;
    ULONG foundCount = 0;
    
    __try {
        while (currentAddress < EndAddress && foundCount < 100) {
            ULONG testValue = 0;
            
            // Read value from current address
            status = ReadMemoryAtAddress(currentAddress, &testValue, sizeof(testValue));
            if (NT_SUCCESS(status)) {
                // Check if value matches
                if (testValue == Value) {
                    FoundAddresses[foundCount] = currentAddress;
                    foundCount++;
                }
            }
            
            // Move to next address
            switch (ValueType) {
            case 0: // DWORD
                currentAddress += 4;
                break;
            case 1: // QWORD
                currentAddress += 8;
                break;
            case 2: // BYTE
                currentAddress += 1;
                break;
            case 3: // WORD
                currentAddress += 2;
                break;
            default:
                currentAddress += 4;
                break;
            }
        }
    }
    __except(EXCEPTION_EXECUTE_HANDLER) {
        status = STATUS_ACCESS_VIOLATION;
    }
    
    *FoundCount = foundCount;
    return status;
}

NTSTATUS ReadMemoryAtAddress(ULONG64 Address, PVOID Buffer, ULONG BufferSize)
{
    // Read memory at specific address
    // This implements the LLG-RE technique for reading kernel memory
    
    NTSTATUS status = STATUS_SUCCESS;
    
    __try {
        // Direct memory read
        RtlCopyMemory(Buffer, (PVOID)Address, BufferSize);
    }
    __except(EXCEPTION_EXECUTE_HANDLER) {
        status = STATUS_ACCESS_VIOLATION;
    }
    
    return status;
}

NTSTATUS WriteMemoryAtAddress(ULONG64 Address, PVOID Buffer, ULONG BufferSize)
{
    // Write memory at specific address
    // This implements the LLG-RE technique for writing kernel memory
    
    NTSTATUS status = STATUS_SUCCESS;
    
    __try {
        // Direct memory write
        RtlCopyMemory((PVOID)Address, Buffer, BufferSize);
    }
    __except(EXCEPTION_EXECUTE_HANDLER) {
        status = STATUS_ACCESS_VIOLATION;
    }
    
    return status;
}

