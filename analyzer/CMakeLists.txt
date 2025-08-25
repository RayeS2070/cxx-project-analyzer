project(cxx-analyzer LANGUAGES CXX C)

find_package(LLVM CONFIG REQUIRED)
find_package(Clang CONFIG REQUIRED)

list(APPEND CMAKE_MODULE_PATH "${LLVM_CMAKE_DIR}")
include(HandleLLVMOptions)
add_definitions(${LLVM_DEFINITIONS})

set(CXXA_MODULE cxx-analazer)

add_library(${CXXA_MODULE} OBJECT)

target_include_directories(
        ${CXXA_MODULE}
        PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_subdirectory(src)

add_subdirectory(tests)

target_link_libraries(${CXXA_MODULE}
        PRIVATE
        fmt::fmt
        spdlog::spdlog
)

# Link against LLVM libraries
target_link_libraries(${CXXA_MODULE}
        PRIVATE
        clang
        clangSupport
        clangAST
        clangAnalysis
        clangASTMatchers
        clangBasic
        clangFrontend
        clangSerialization
        clangFrontend
        clangFrontendTool
        clangTooling

        #LLVMDemangle
        #LLVMSupport
        #LLVMTableGen
        #LLVMTableGenGlobalISel
        #LLVMTableGenCommon
        #LLVMCore
        #LLVMFuzzerCLI
        #LLVMFuzzMutate
        #LLVMFileCheck
        #LLVMInterfaceStub
        #LLVMIRPrinter
        #LLVMIRReader
        #LLVMCodeGenTypes
        #LLVMCodeGen
        #LLVMSelectionDAG
        #LLVMAsmPrinter
        #LLVMMIRParser
        #LLVMGlobalISel
        #LLVMBinaryFormat
        #LLVMBitReader
        #LLVMBitWriter
        #LLVMBitstreamReader
        #LLVMDWARFLinker
        #LLVMDWARFLinkerClassic
        #LLVMDWARFLinkerParallel
        #LLVMExtensions
        #LLVMFrontendDriver
        #LLVMFrontendHLSL
        #LLVMFrontendOpenACC
        #LLVMFrontendOpenMP
        #LLVMFrontendOffloading
        #LLVMTransformUtils
        #LLVMInstrumentation
        #LLVMAggressiveInstCombine
        #LLVMInstCombine
        #LLVMScalarOpts
        #LLVMipo
        #LLVMVectorize
        #LLVMObjCARCOpts
        #LLVMCoroutines
        #LLVMCFGuard
        #LLVMHipStdPar
        #LLVMLinker
        #LLVMAnalysis
        #LLVMLTO
        #LLVMMC
        #LLVMMCParser
        #LLVMMCDisassembler
        #LLVMMCA
        #LLVMObjCopy
        #LLVMObject
        #LLVMObjectYAML
        #LLVMOption
        #LLVMRemarks
        #LLVMDebuginfod
        #LLVMDebugInfoDWARF
        #LLVMDebugInfoGSYM
        #LLVMDebugInfoLogicalView
        #LLVMDebugInfoMSF
        #LLVMDebugInfoCodeView
        #LLVMDebugInfoPDB
        #LLVMSymbolize
        #LLVMDebugInfoBTF
        #LLVMDWP
        #LLVMExecutionEngine
        #LLVMInterpreter
        #LLVMJITLink
        #LLVMMCJIT
        #LLVMOrcJIT
        #LLVMOrcDebugging
        #LLVMOrcShared
        #LLVMOrcTargetProcess
        #LLVMRuntimeDyld
        #LLVMTarget
        #LLVMX86CodeGen
        #LLVMX86AsmParser
        #LLVMX86Disassembler
        #LLVMX86TargetMCA
        #LLVMX86Desc
        #LLVMX86Info
        #LLVMAsmParser
        #LLVMLineEditor
        #LLVMProfileData
        #LLVMCoverage
        #LLVMPasses
        #LLVMTargetParser
        #LLVMTextAPI
        #LLVMTextAPIBinaryReader
        #LLVMDlltoolDriver
        #LLVMLibDriver
        #LLVMXRay
        #LLVMWindowsDriver
        #LLVMWindowsManifest
        #LTO
        #bugpoint
        #llc
        #lli
        #LLVMCFIVerify
        #LLVMDiff
        #LLVMExegesisX86
        #LLVMExegesis
        #llvm-jitlink
        #llvm-lto2
        #opt
        #Remarks
)
