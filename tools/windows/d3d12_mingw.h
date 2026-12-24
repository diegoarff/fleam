/* Lets sources written for Microsoft's d3d12.h compile with mingw-w64's. */
#include <windows.h>
#include <d3d12.h>
#include <d3d12sdklayers.h>
#undef ID3D12DescriptorHeap_GetCPUDescriptorHandleForHeapStart
#undef ID3D12DescriptorHeap_GetGPUDescriptorHandleForHeapStart
#define ID3D12DescriptorHeap_GetCPUDescriptorHandleForHeapStart(This, out) ((This)->lpVtbl->GetCPUDescriptorHandleForHeapStart(This, out))
#define ID3D12DescriptorHeap_GetGPUDescriptorHandleForHeapStart(This, out) ((This)->lpVtbl->GetGPUDescriptorHandleForHeapStart(This, out))
