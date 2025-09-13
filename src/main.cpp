#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3native.h>
#include <d3d12.h>
#include <dxgi1_6.h>
#include <wrl/client.h>

using Microsoft::WRL::ComPtr;

#include<iostream>

int main() {

    glfwInit();
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    GLFWwindow* window = glfwCreateWindow(800, 600, "DX12 Window", NULL, NULL);
    HWND hwnd = glfwGetWin32Window(window);

    UINT dxgiFactoryFlags = 0;
    ComPtr<IDXGIFactory4> factory;
    CreateDXGIFactory2(dxgiFactoryFlags, IID_PPV_ARGS(&factory));

    ComPtr<IDXGIAdapter1> adapter;

    for (
        UINT adapterIndex = 0;
        factory->EnumAdapters1(adapterIndex, &adapter) != DXGI_ERROR_NOT_FOUND;
        ++adapterIndex
    ) {

        DXGI_ADAPTER_DESC1 desc;
        adapter->GetDesc1(&desc);

        std::cout << "  Vendor ID: 0x" << std::hex << desc.VendorId << std::dec << std::endl;
        std::cout << "  Device ID: 0x" << std::hex << desc.DeviceId << std::dec << std::endl;
        std::cout << "  Subsystem ID: 0x" << std::hex << desc.SubSysId << std::dec << std::endl;
        std::cout << "  Revision: " << desc.Revision << std::endl;
        std::cout << "  Dedicated Video Memory: " << desc.DedicatedVideoMemory / (1024 * 1024) << " MB" << std::endl;
        std::cout << "  Dedicated System Memory: " << desc.DedicatedSystemMemory / (1024 * 1024) << " MB" << std::endl;
        std::cout << "  Shared System Memory: " << desc.SharedSystemMemory / (1024 * 1024) << " MB" << std::endl;

        std::cout << "  Flags: ";
        if (desc.Flags & DXGI_ADAPTER_FLAG_REMOTE) std::cout << "REMOTE ";
        if (desc.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) std::cout << "SOFTWARE ";
        if (desc.Flags == 0) std::cout << "NONE";

        std::cout << std::endl;

        ComPtr<ID3D12Device> device;
        if (SUCCEEDED(D3D12CreateDevice(adapter.Get(), D3D_FEATURE_LEVEL_11_0, IID_PPV_ARGS(&device)))) {

            std::cout << "  D3D12 Support: YES" << std::endl;
            D3D12_FEATURE_DATA_D3D12_OPTIONS features;
            if (SUCCEEDED(device->CheckFeatureSupport(D3D12_FEATURE_D3D12_OPTIONS, &features, sizeof(features)))) {
                std::cout << "  Resource Binding Tier: " << features.ResourceBindingTier << std::endl;
                std::cout << "  Tiled Resources Tier: " << features.TiledResourcesTier << std::endl;
            }
        } else {
            std::cout << "  D3D12 Support: NO" << std::endl;
        }

    }

    ComPtr<ID3D12Device> device;
    D3D12CreateDevice(nullptr, D3D_FEATURE_LEVEL_12_0, IID_PPV_ARGS(&device));

    DXGI_SWAP_CHAIN_DESC1 swapChainDesc = {};
    swapChainDesc.Width = 800;
    swapChainDesc.Height = 600;
    swapChainDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    swapChainDesc.BufferCount = 2;
    swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    swapChainDesc.SampleDesc.Count = 1;

    ComPtr<IDXGISwapChain1> swapChain;

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        // Здесь DX12 рендеринг!
        // commandList->ClearRenderTargetView(...);
        // commandList->DrawInstanced(...);

        // swapChain->Present(1, 0);
    }
    
    glfwTerminate();
    return 0;
}