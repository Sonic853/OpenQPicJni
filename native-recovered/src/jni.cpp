#include "qpic_jni.hpp"
#include <atomic>
#include <cstring>
#include <limits>

namespace qpic {
namespace {
struct Methods {
    jclass integer = nullptr;
    jclass real = nullptr;
    jclass file = nullptr;
    jmethodID integerCtor = nullptr;
    jmethodID realCtor = nullptr;
    jmethodID getPath = nullptr;
} methods;
std::mutex initMutex;
std::string externalRoot;

jclass globalClass(JNIEnv* env, const char* name) {
    jclass local = env->FindClass(name);
    if (!local) return nullptr;
    jclass global = static_cast<jclass>(env->NewGlobalRef(local));
    env->DeleteLocalRef(local);
    return global;
}
void clear(JNIEnv* env, Methods& m) {
    if (m.integer) env->DeleteGlobalRef(m.integer);
    if (m.real) env->DeleteGlobalRef(m.real);
    if (m.file) env->DeleteGlobalRef(m.file);
    m = {};
}
bool initMethods(JNIEnv* env) {
    if (methods.getPath) return true;
    Methods m;
    if ((m.integer = globalClass(env, "java/lang/Integer")) &&
        (m.integerCtor = env->GetMethodID(m.integer, "<init>", "(I)V")) &&
        (m.real = globalClass(env, "java/lang/Double")) &&
        (m.realCtor = env->GetMethodID(m.real, "<init>", "(D)V")) &&
        (m.file = globalClass(env, "java/io/File")) &&
        (m.getPath = env->GetMethodID(m.file, "getPath", "()Ljava/lang/String;"))) {
        methods = m;
        return true;
    }
    clear(env, m);
    return false;
}
}

jint nextHandle() {
    static std::atomic<unsigned> next{1};
    unsigned id = next.load(std::memory_order_relaxed);
    while (id <= static_cast<unsigned>(std::numeric_limits<jint>::max())) {
        if (next.compare_exchange_weak(id, id + 1, std::memory_order_relaxed))
            return static_cast<jint>(id);
    }
    return 0;
}
jobject boxInt(JNIEnv* env, jint n) {
    return methods.integer ? env->NewObject(methods.integer, methods.integerCtor, n) : nullptr;
}
jobject boxDouble(JNIEnv* env, jdouble n) {
    return methods.real ? env->NewObject(methods.real, methods.realCtor, n) : nullptr;
}
jstring fileGetPath(JNIEnv* env, jobject file) {
    if (!file || !methods.file || !env->IsInstanceOf(file, methods.file)) return nullptr;
    return static_cast<jstring>(env->CallObjectMethod(file, methods.getPath));
}
std::string storageRoot() {
    std::lock_guard<std::mutex> lock(initMutex);
    return externalRoot;
}
} // namespace qpic

// Original loader: JniUtils.<clinit> calls init, not JNI_OnLoad.
extern "C" JNIEXPORT jint JNICALL QPIC(init)(JNIEnv* env, jclass, jstring directory) {
    using namespace qpic;
    std::lock_guard<std::mutex> lock(initMutex);
    if (!initMethods(env)) return 0;
    UtfChars root(env, directory);
    if (root.get()) {
        const size_t length = std::strlen(root.get());
        if (length && length < 1020) {
            try {
                std::string path(root.get(), length);
                if (path.back() != '/') path.push_back('/');
                externalRoot.swap(path);
            } catch (const std::bad_alloc&) {
                return 0;
            }
        }
    }
    return initGif(); // Its numerical value is not an application success code.
}

extern "C" JNIEXPORT void JNICALL JNI_OnUnload(JavaVM* vm, void*) {
    JNIEnv* env = nullptr;
    if (vm->GetEnv(reinterpret_cast<void**>(&env), JNI_VERSION_1_6) == JNI_OK)
        qpic::clear(env, qpic::methods);
}
