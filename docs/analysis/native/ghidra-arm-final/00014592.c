/* Ghidra pseudocode; not original source. ReleaseStringUTFChars */

/* _JNIEnv::ReleaseStringUTFChars(_jstring*, char const*) */

void _JNIEnv::ReleaseStringUTFChars(void **arg0,void *arg1,void *arg2)

{
  (**(code **)((int)*arg0 + 0x2a8))();
  return;
}


