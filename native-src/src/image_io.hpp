#pragma once

#include <cerrno>
#include <cstddef>
#include <sys/stat.h>
#include <unistd.h>

namespace qpic {

inline bool readAt(int fd, void* destination, std::size_t size, off_t offset) {
    auto* out = static_cast<unsigned char*>(destination);
    while (size) {
        ssize_t n = ::pread(fd, out, size, offset);
        if (n < 0 && errno == EINTR) continue;
        if (n <= 0) return false;
        out += n;
        offset += n;
        size -= static_cast<std::size_t>(n);
    }
    return true;
}

inline off_t fileLength(int fd) {
    struct stat st{};
    if (fd < 0 || ::fstat(fd, &st) != 0) return -1;
    if (st.st_size > 0 || S_ISREG(st.st_mode)) return st.st_size;
    // Some provider descriptors are seekable but do not report a size.
    off_t pos = ::lseek(fd, 0, SEEK_CUR);
    if (pos < 0) return -1;
    off_t length = ::lseek(fd, 0, SEEK_END);
    return ::lseek(fd, pos, SEEK_SET) == pos ? length : -1;
}

} // namespace qpic
