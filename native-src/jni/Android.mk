LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)
LOCAL_MODULE := qpicjni156
LOCAL_SRC_FILES := ../src/jni.cpp ../src/exif.cpp ../src/files.cpp ../src/scanner.cpp ../src/gif.cpp ../src/apng.cpp
LOCAL_CPP_FEATURES := exceptions
LOCAL_CPPFLAGS := -std=c++1z -Wall -Wextra -fvisibility=hidden -fvisibility-inlines-hidden
LOCAL_LDFLAGS := -Wl,--version-script,$(LOCAL_PATH)/exports.map
ifeq ($(TARGET_ARCH_ABI),arm64-v8a)
# The common page size also separates RELRO from writable data with older linkers.
LOCAL_LDFLAGS += -Wl,-z,max-page-size=16384 -Wl,-z,common-page-size=16384
endif
LOCAL_LDLIBS := -ldl -lz
include $(BUILD_SHARED_LIBRARY)
