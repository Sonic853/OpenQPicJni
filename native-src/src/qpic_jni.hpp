#pragma once
#include <jni.h>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>

#define QPIC(name) Java_com_alensw_jni_JniUtils_##name

namespace qpic {
// The public DEX contract is jint even on 64-bit VMs. IDs are process-wide,
// typed by their owning table, and are never recycled while the DSO is loaded.
jint nextHandle();

template<class T> class Handles {
    mutable std::mutex mutex_;
    std::unordered_map<jint, std::shared_ptr<T>> entries_;
public:
    jint add(std::shared_ptr<T> p) {
        if (!p) return 0;
        const jint id = nextHandle();
        if (id == 0) return 0;
        std::lock_guard<std::mutex> lock(mutex_);
        try {
            entries_.emplace(id, std::move(p));
            return id;
        } catch (const std::bad_alloc&) {
            return 0;
        }
    }
    std::shared_ptr<T> get(jint id) const {
        std::lock_guard<std::mutex> lock(mutex_);
        const auto it = entries_.find(id);
        return it == entries_.end() ? nullptr : it->second;
    }
    void erase(jint id) {
        std::lock_guard<std::mutex> lock(mutex_);
        entries_.erase(id);
    }
};

class UtfChars {
    JNIEnv* env_;
    jstring str_;
    const char* bytes_;
public:
    UtfChars(JNIEnv* env, jstring str) : env_(env), str_(str),
        bytes_(str ? env->GetStringUTFChars(str, nullptr) : nullptr) {}
    ~UtfChars() {
        if (bytes_) env_->ReleaseStringUTFChars(str_, bytes_);
    }
    UtfChars(const UtfChars&) = delete;
    UtfChars& operator=(const UtfChars&) = delete;
    const char* get() const { return bytes_; }
};

jobject boxInt(JNIEnv*, jint);
jobject boxDouble(JNIEnv*, jdouble);
jstring fileGetPath(JNIEnv*, jobject);
std::string storageRoot();
jint initGif();
} // namespace qpic
