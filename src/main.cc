#include <array>
#include <cassert>
#include <memory_resource>
#include <print>
#include <string>
#include <vector>

struct Arena : std::pmr::memory_resource {
    std::byte* begin;
    std::byte* current;
    std::byte* end;

    Arena() {
        const auto DEFAULT_SIZE = 256 * 1024 * 1024;
        begin = static_cast<std::byte*>(malloc(DEFAULT_SIZE));
        current = begin;
        end = begin + DEFAULT_SIZE;
    }

    ~Arena() {
        free(begin);
    }

    auto reset() -> void {
        current = begin;
    }

   private:
    static auto align_up(std::byte* p, std::size_t alignment) -> std::byte* {
        auto addr = reinterpret_cast<std::uintptr_t>(p);
        auto aligned = (addr + alignment - 1) & ~(alignment - 1);
        return reinterpret_cast<std::byte*>(aligned);
    }

    auto do_allocate(std::size_t bytes, std::size_t alignment) -> void* override {
        std::byte* aligned = align_up(current, alignment);

        assert(aligned + bytes <= end);
        current = aligned + bytes;
        return aligned;
    }

    auto do_deallocate(void* p, std::size_t bytes, std::size_t alignment) -> void override {}

    auto do_is_equal(const std::pmr::memory_resource& other) const noexcept -> bool override {
        return this == &other;
    }
};

template <typename T>
using vector = std::pmr::vector<T>;

using string = std::pmr::string;

int main() {
    Arena arena;
    vector<string> a({"hello", "siema"}, &arena);

    std::print("hello, {}\n", a);

    return 0;
}
