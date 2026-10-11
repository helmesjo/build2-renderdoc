// Stub for the NVIDIA counters, used if config.librenderdoc.nvperf is false.
// Init() fails, so the drivers delete the object and use no NVIDIA counters.
// The other functions are never called and only needed to link.

#include "nv_d3d11_counters.h"
#include "nv_d3d12_counters.h"
#include "nv_gl_counters.h"
#include "nv_vk_counters.h"

NVVulkanCounters::NVVulkanCounters()
{
  m_Impl = NULL;
}

NVVulkanCounters::~NVVulkanCounters()
{
}

bool NVVulkanCounters::Init(WrappedVulkan *)
{
  return false;
}

rdcarray<GPUCounter> NVVulkanCounters::EnumerateCounters() const
{
  return {};
}

bool NVVulkanCounters::HasCounter(GPUCounter) const
{
  return false;
}

CounterDescription NVVulkanCounters::DescribeCounter(GPUCounter) const
{
  return {};
}

rdcarray<CounterResult> NVVulkanCounters::FetchCounters(const rdcarray<GPUCounter> &, WrappedVulkan *)
{
  return {};
}

NVGLCounters::NVGLCounters()
{
  m_Impl = NULL;
}

NVGLCounters::~NVGLCounters()
{
}

bool NVGLCounters::Init(WrappedOpenGL *)
{
  return false;
}

rdcarray<GPUCounter> NVGLCounters::EnumerateCounters() const
{
  return {};
}

bool NVGLCounters::HasCounter(GPUCounter) const
{
  return false;
}

CounterDescription NVGLCounters::DescribeCounter(GPUCounter) const
{
  return {};
}

rdcarray<CounterResult> NVGLCounters::FetchCounters(const rdcarray<GPUCounter> &, WrappedOpenGL *)
{
  return {};
}

NVD3D11Counters::NVD3D11Counters()
{
  m_Impl = NULL;
}

NVD3D11Counters::~NVD3D11Counters()
{
}

bool NVD3D11Counters::Init(WrappedID3D11Device *)
{
  return false;
}

rdcarray<GPUCounter> NVD3D11Counters::EnumerateCounters() const
{
  return {};
}

bool NVD3D11Counters::HasCounter(GPUCounter) const
{
  return false;
}

CounterDescription NVD3D11Counters::DescribeCounter(GPUCounter) const
{
  return {};
}

rdcarray<CounterResult> NVD3D11Counters::FetchCounters(const rdcarray<GPUCounter> &, D3D11Replay *,
                                                       WrappedID3D11Device *,
                                                       WrappedID3D11DeviceContext *)
{
  return {};
}

NVD3D12Counters::NVD3D12Counters()
{
  m_Impl = NULL;
}

NVD3D12Counters::~NVD3D12Counters()
{
}

bool NVD3D12Counters::Init(WrappedID3D12Device &)
{
  return false;
}

rdcarray<GPUCounter> NVD3D12Counters::EnumerateCounters(WrappedID3D12Device &) const
{
  return {};
}

bool NVD3D12Counters::HasCounter(GPUCounter) const
{
  return false;
}

CounterDescription NVD3D12Counters::DescribeCounter(GPUCounter) const
{
  return {};
}

rdcarray<CounterResult> NVD3D12Counters::FetchCounters(const rdcarray<GPUCounter> &,
                                                       WrappedID3D12Device &)
{
  return {};
}
