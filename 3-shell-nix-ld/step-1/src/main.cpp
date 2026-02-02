#include <iostream>
#include <string>
#include <vector>
#include <zlib.h>

#include "build-info.h"

std::vector<unsigned char> compress_str(const std::string& input) {
    uLong src_len = static_cast<uLong>(input.size());
    uLong bound = compressBound(src_len);
    std::vector<unsigned char> out(bound);

    uLongf out_len = bound;
    int rc = compress2(out.data(), &out_len,
                       reinterpret_cast<const Bytef*>(input.data()), src_len,
                       Z_BEST_SPEED);
    if (rc != Z_OK) {
        throw std::runtime_error("compress2 failed");
    }
    out.resize(out_len);
    return out;
}

std::string decompress_str(const std::vector<unsigned char>& input, size_t original_size_hint) {
    std::vector<unsigned char> out(original_size_hint);
    uLongf out_len = static_cast<uLongf>(out.size());

    int rc = uncompress(out.data(), &out_len, input.data(), static_cast<uLong>(input.size()));
    if (rc != Z_OK) {
        throw std::runtime_error("uncompress failed (hint too small?)");
    }
    return std::string(reinterpret_cast<char*>(out.data()), out_len);
}

int main() {
    std::string msg = "Hello, World, but with needless tooling. Humans love that.";

    std::cout << "Build info:\n";
    std::cout << "  GIT: " << BUILD_GIT_SHA << "\n";
    std::cout << "  TIME: " << BUILD_TIME_UTC << "\n";
    std::cout << "  COMPILER: " << BUILD_COMPILER << "\n\n";

    auto compressed = compress_str(msg);
    auto roundtrip = decompress_str(compressed, msg.size() * 4);

    std::cout << "Original bytes:   " << msg.size() << "\n";
    std::cout << "Compressed bytes: " << compressed.size() << "\n";
    std::cout << "Roundtrip:        " << roundtrip << "\n";
}
