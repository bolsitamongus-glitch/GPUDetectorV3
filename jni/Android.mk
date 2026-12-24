LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)
LOCAL_MODULE := GPUDetectorV3
LOCAL_SRC_FILES := main.cpp include/mod/logger.cpp
LOCAL_C_INCLUDES := $(LOCAL_PATH)/include
LOCAL_CPPFLAGS += -std=c++17
LOCAL_CFLAGS += -O2 -mfloat-abi=softfp -DNDEBUG
LOCAL_LDLIBS += -llog -lEGL -lGLESv2 -ldl
include $(BUILD_SHARED_LIBRARY)
