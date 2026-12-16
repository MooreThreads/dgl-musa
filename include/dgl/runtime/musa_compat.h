/**
 *  Copyright (c) 2026 by Contributors
 * @file dgl/runtime/musa_compat.h
 * @brief CUDA spelling compatibility for DGL's initial MUSA port.
 */
#ifndef DGL_RUNTIME_MUSA_COMPAT_H_
#define DGL_RUNTIME_MUSA_COMPAT_H_

#include <mublas.h>
#include <musa_runtime.h>
#include <murand.h>
#include <musparse.h>

// DGL's upstream kernels spell explicit Thrust execution policies as
// thrust::cuda.  The MUSA CCCL fork exposes the compatible backend as
// thrust::musa.
namespace thrust {
namespace musa {}
namespace cuda = musa;
}  // namespace thrust

// Keep this first seam deliberately small: it covers cuda_common.h and lets
// later source files fail on their first still-unmapped API instead of on the
// four CUDA-only includes.
#define CUresult MUresult
#define CUDA_SUCCESS MUSA_SUCCESS
#define CUDA_ERROR_DEINITIALIZED MUSA_ERROR_DEINITIALIZED
#define cuGetErrorName muGetErrorName

#define cudaError_t musaError_t
#define cudaSuccess musaSuccess
#define cudaErrorCudartUnloading musaErrorMusartUnloading
#define cudaGetErrorString musaGetErrorString
#define cudaGetLastError musaGetLastError
#define cudaStream_t musaStream_t
#define cudaDataType_t musaDataType_t

// Runtime API spellings used by cuda_device_api.cc and the GPU utility
// headers.  Keep the aliases here so source files never include CUDA runtime
// headers when DGL_USE_MUSA is selected.
#define cudaDevAttrClockRate musaDevAttrClockRate
#define cudaDevAttrComputeCapabilityMajor musaDevAttrComputeCapabilityMajor
#define cudaDevAttrComputeCapabilityMinor musaDevAttrComputeCapabilityMinor
#define cudaDevAttrMaxBlockDimX musaDevAttrMaxBlockDimX
#define cudaDevAttrMaxBlockDimY musaDevAttrMaxBlockDimY
#define cudaDevAttrMaxBlockDimZ musaDevAttrMaxBlockDimZ
#define cudaDevAttrMaxSharedMemoryPerBlock musaDevAttrMaxSharedMemoryPerBlock
#define cudaDevAttrMaxThreadsPerBlock musaDevAttrMaxThreadsPerBlock
#define cudaDevAttrMultiProcessorCount musaDevAttrMultiProcessorCount
#define cudaDevAttrWarpSize musaDevAttrWarpSize
#define cudaDeviceGetAttribute musaDeviceGetAttribute
#define cudaDeviceProp musaDeviceProp
#define cudaErrorInitializationError musaErrorInitializationError
#define cudaErrorInsufficientDriver musaErrorInsufficientDriver
#define cudaErrorInvalidDevice musaErrorInvalidDevice
#define cudaErrorInvalidValue musaErrorInvalidValue
#define cudaErrorNoDevice musaErrorNoDevice
#define cudaEventCreate musaEventCreate
#define cudaEventDestroy musaEventDestroy
#define cudaEventRecord musaEventRecord
#define cudaEvent_t musaEvent_t
#define cudaFree musaFree
#define cudaFreeHost musaFreeHost
#define cudaGetDevice musaGetDevice
#define cudaGetDeviceCount musaGetDeviceCount
#define cudaGetDeviceProperties musaGetDeviceProperties
#define cudaHostRegister musaHostRegister
#define cudaHostRegisterDefault musaHostRegisterDefault
#define cudaHostGetDevicePointer musaHostGetDevicePointer
#define cudaHostUnregister musaHostUnregister
#define cudaMalloc musaMalloc
#define cudaMemcpyAsync musaMemcpyAsync
#define cudaMemcpyDeviceToDevice musaMemcpyDeviceToDevice
#define cudaMemcpyDeviceToHost musaMemcpyDeviceToHost
#define cudaMemcpyHostToDevice musaMemcpyHostToDevice
#define cudaMemcpyKind musaMemcpyKind
#define cudaMemcpyPeerAsync musaMemcpyPeerAsync
#define cudaMemcpyFromSymbol musaMemcpyFromSymbol
#define cudaMemsetAsync musaMemsetAsync
#define cudaMemoryTypeHost musaMemoryTypeHost
#define cudaPointerAttributes musaPointerAttributes
#define cudaPointerGetAttributes musaPointerGetAttributes
#define cudaSetDevice musaSetDevice
#define cudaStreamCreateWithFlags musaStreamCreateWithFlags
#define cudaStreamDestroy musaStreamDestroy
#define cudaStreamNonBlocking musaStreamNonBlocking
#define cudaStreamSynchronize musaStreamSynchronize
#define cudaStreamWaitEvent musaStreamWaitEvent

#define cublasHandle_t mublasHandle_t
#define cublasOperation_t mublasOperation_t
#define cublasStatus_t mublasStatus_t
#define CUBLAS_STATUS_SUCCESS MUBLAS_STATUS_SUCCESS
#define CUBLAS_STATUS_EXECUTION_FAILED MUBLAS_STATUS_EXECUTION_FAILED
#define CUBLAS_COMPUTE_32F MUBLAS_COMPUTE_32F
#define CUBLAS_GEMM_DEFAULT_TENSOR_OP MUBLAS_GEMM_DEFAULT_TENSOR_OP
#define CUBLAS_OP_N MUBLAS_OP_N
#define CUBLAS_OP_T MUBLAS_OP_T
#define cublasCreate mublasCreate
#define cublasDgemm mublasDgemm
#define cublasDgeam mublasDgeam
#define cublasGemmEx mublasGemmEx
#define cublasHgemm mublasHgemm
#define cublasSetStream mublasSetStream
#define cublasSgemm mublasSgemm
#define cublasSgeam mublasSgeam

#define curandStatus_t murandStatus_t
#define CURAND_STATUS_SUCCESS MURAND_STATUS_SUCCESS
#define CURAND_STATUS_VERSION_MISMATCH MURAND_STATUS_VERSION_MISMATCH
#define CURAND_STATUS_NOT_INITIALIZED MURAND_STATUS_NOT_INITIALIZED
#define CURAND_STATUS_ALLOCATION_FAILED MURAND_STATUS_ALLOCATION_FAILED
#define CURAND_STATUS_TYPE_ERROR MURAND_STATUS_TYPE_ERROR
#define CURAND_STATUS_OUT_OF_RANGE MURAND_STATUS_OUT_OF_RANGE
#define CURAND_STATUS_LENGTH_NOT_MULTIPLE MURAND_STATUS_LENGTH_NOT_MULTIPLE
#define CURAND_STATUS_DOUBLE_PRECISION_REQUIRED \
  MURAND_STATUS_DOUBLE_PRECISION_REQUIRED
#define CURAND_STATUS_LAUNCH_FAILURE MURAND_STATUS_LAUNCH_FAILURE
#define CURAND_STATUS_PREEXISTING_FAILURE MURAND_STATUS_PREEXISTING_FAILURE
#define CURAND_STATUS_INITIALIZATION_FAILED MURAND_STATUS_INITIALIZATION_FAILED
#define CURAND_STATUS_ARCH_MISMATCH MURAND_STATUS_ARCH_MISMATCH
#define CURAND_STATUS_INTERNAL_ERROR MURAND_STATUS_INTERNAL_ERROR

// Device-side murand keeps the CUDA API shape but uses the MUSA prefix.
// These aliases are consumed after a source includes murand_kernel.h.
#define curandState murandState
#define curandStatePhilox4_32_10_t murandStatePhilox4_32_10_t
#define curand murand
#define curand4 murand4
#define curand_init murand_init
#define curand_normal murand_normal
#define curand_uniform murand_uniform

#define cusparseHandle_t musparseHandle_t
#define cusparseStatus_t musparseStatus_t
#define cusparseIndexType_t musparseIndexType_t
#define CUSPARSE_STATUS_SUCCESS MUSPARSE_STATUS_SUCCESS
#define CUSPARSE_STATUS_INSUFFICIENT_RESOURCES \
  MUSPARSE_STATUS_INSUFFICIENT_RESOURCES
#define CUSPARSE_INDEX_32I MUSPARSE_INDEX_32I
#define CUSPARSE_INDEX_64I MUSPARSE_INDEX_64I
#define CUSPARSE_INDEX_BASE_ZERO MUSPARSE_INDEX_BASE_ZERO
#define CUSPARSE_MATRIX_TYPE_GENERAL MUSPARSE_MATRIX_TYPE_GENERAL
#define CUSPARSE_OPERATION_NON_TRANSPOSE MUSPARSE_OPERATION_NON_TRANSPOSE
#define CUSPARSE_ORDER_ROW MUSPARSE_ORDER_ROW
#define CUSPARSE_POINTER_MODE_HOST MUSPARSE_POINTER_MODE_HOST
#define CUSPARSE_SPMM_CSR_ALG2 MUSPARSE_SPMM_CSR_ALG2
#define CUSPARSE_SPMM_CSR_ALG3 MUSPARSE_SPMM_CSR_ALG3
#define CUSPARSE_SPGEMM_ALG2 MUSPARSE_SPGEMM_ALG2
#define CUSPARSE_SPGEMM_ALG3 MUSPARSE_SPGEMM_ALG3
#define CUSPARSE_SPGEMM_DEFAULT MUSPARSE_SPGEMM_DEFAULT
#define cusparseMatDescr_t musparseMatDescr_t
#define cusparseDnMatDescr_t musparseDnMatDescr_t
#define cusparseSpMMAlg_t musparseSpMMAlg_t
#define cusparseSpGEMMAlg_t musparseSpGEMMAlg_t
#define cusparseSpGEMMDescr_t musparseSpGEMMDescr_t
#define cusparseSpMatDescr_t musparseSpMatDescr_t
#define cusparseCreate musparseCreate
#define cusparseCreateCsr musparseCreateCsr
#define cusparseCreateDnMat musparseCreateDnMat
#define cusparseCreateMatDescr musparseCreateMatDescr
#define cusparseDestroyMatDescr musparseDestroyMatDescr
#define cusparseDestroyDnMat musparseDestroyDnMat
#define cusparseDestroySpMat musparseDestroySpMat
#define cusparseCsrSetPointers musparseCsrSetPointers
#define cusparseSetStream musparseSetStream
#define cusparseSetPointerMode musparseSetPointerMode
#define cusparseSetMatIndexBase musparseSetMatIndexBase
#define cusparseSetMatType musparseSetMatType
#define cusparseSpGEMM_compute musparseSpGEMM_compute
#define cusparseSpGEMM_copy musparseSpGEMM_copy
#define cusparseSpGEMM_createDescr musparseSpGEMM_createDescr
#define cusparseSpGEMM_destroyDescr musparseSpGEMM_destroyDescr
#define cusparseSpGEMM_estimateMemory musparseSpGEMM_estimateMemory
#define cusparseSpGEMM_getNumProducts musparseSpGEMM_getNumProducts
#define cusparseSpGEMM_workEstimation musparseSpGEMM_workEstimation
#define cusparseSpMM musparseSpMM
#define cusparseSpMM_bufferSize musparseSpMM_bufferSize
#define cusparseSpMatGetSize musparseSpMatGetSize
#define cusparseXcoo2csr musparseXcoo2csr
#define cusparseXcoosort_bufferSizeExt musparseXcoosort_bufferSizeExt
#define cusparseXcoosortByRow musparseXcoosortByRow
#define cusparseXcsr2coo musparseXcsr2coo
#define cusparseDcsrgeam2 musparseDcsrgeam2
#define cusparseDcsrgeam2_bufferSizeExt musparseDcsrgeam2_bufferSizeExt
#define cusparseScsrgeam2 musparseScsrgeam2
#define cusparseScsrgeam2_bufferSizeExt musparseScsrgeam2_bufferSizeExt
#define cusparseXcsrgeam2Nnz musparseXcsrgeam2Nnz
#define cusparseXcsrsort musparseXcsrsort
#define cusparseXcsrsort_bufferSizeExt musparseXcsrsort_bufferSizeExt

#define CUDART_VERSION MUSART_VERSION
#define CUDA_R_16F MUSA_R_16F
#define CUDA_R_16BF MUSA_R_16BF
#define CUDA_R_32F MUSA_R_32F
#define CUDA_R_64F MUSA_R_64F
#define __nv_bfloat16 __mt_bfloat16

#endif  // DGL_RUNTIME_MUSA_COMPAT_H_
