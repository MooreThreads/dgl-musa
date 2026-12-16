#include <dgl/runtime/musa_compat.h>

#include <type_traits>

static_assert(std::is_same<cudaError_t, musaError_t>::value, "error type");
static_assert(std::is_same<cudaStream_t, musaStream_t>::value, "stream type");
static_assert(
    std::is_same<cusparseHandle_t, musparseHandle_t>::value,
    "sparse handle type");
static_assert(
    std::is_same<cublasHandle_t, mublasHandle_t>::value,
    "BLAS handle type");
static_assert(std::is_same<cudaEvent_t, musaEvent_t>::value, "event type");
static_assert(
    std::is_same<cudaMemcpyKind, musaMemcpyKind>::value, "copy kind type");
static_assert(
    std::is_same<cudaPointerAttributes, musaPointerAttributes>::value,
    "pointer attributes type");

// Compile (but do not run) the runtime calls used by cuda_device_api.cc.  This
// catches missing CUDA-to-MUSA aliases without requiring a GPU or linking DGL.
void dgl_musa_runtime_api_compile(void* pointer, int device) {
  int count = 0;
  cudaDeviceProp properties;
  cudaPointerAttributes attributes;
  cudaStream_t stream;
  cudaEvent_t event;
  cudaGetDeviceCount(&count);
  cudaSetDevice(device);
  cudaDeviceGetAttribute(&count, cudaDevAttrWarpSize, device);
  cudaGetDeviceProperties(&properties, device);
  cudaMalloc(&pointer, sizeof(int));
  cudaMemcpyAsync(
      pointer, pointer, sizeof(int), cudaMemcpyDeviceToDevice, nullptr);
  cudaStreamCreateWithFlags(&stream, cudaStreamNonBlocking);
  cudaEventCreate(&event);
  cudaEventRecord(event, stream);
  cudaStreamWaitEvent(stream, event, 0);
  cudaPointerGetAttributes(&attributes, pointer);
  cudaEventDestroy(event);
  cudaStreamDestroy(stream);
  cudaFree(pointer);
}

__global__ void dgl_musa_runtime_compat_kernel(int* output) {
  if (threadIdx.x == 0) output[0] = 1;
}
