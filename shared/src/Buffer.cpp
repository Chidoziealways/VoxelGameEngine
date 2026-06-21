//
// Created by Hanzo on 5/26/2026.
//

export module net.Buffer;

import std.compat;

namespace net {
    export struct Buffer {
        std::vector<uint8_t> data;
        size_t readPos = 0;

        void append(uint8_t* src, size_t size) {
            data.insert(data.end(), src, src + size);
        }

        // check how many unread bytes remain
        size_t readableBytes() const {
            return data.size() - readPos;
        }

        // read raw bytes into a destination buffer
        void readBytes(void* dest, size_t size) {
            if (readableBytes() < size) {
                throw std::runtime_error("Buffer underflow (not enough data)");
            }

            std::memcpy(dest, data.data() + readPos, size);
            readPos += size;
        }

        void peekBytes(void* dest, size_t size) const {
            if (readableBytes() < size) {
                throw std::runtime_error("Buffer underflow (peek)");
            }

            std::memcpy(dest, data.data() + readPos, size);
        }

        // read a typed value (like Minecraft codecs)
        template<typename T>
        T read() {
            T value;
            readBytes(&value, sizeof(T));
            return value;
        }

        // optional: reset + clean consumed memory
        void cleanup() {
            if (readPos == 0) return;

            data.erase(data.begin(), data.begin() + readPos);
            readPos = 0;
        }

        // optional safety helper
        bool has(size_t size) const {
            return readableBytes() >= size;
        }
    };
}