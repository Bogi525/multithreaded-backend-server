#include "kv_store.hpp"

#include <iostream>
#include <optional>
#include <string>

int main() {
    KVStore store;
    int failures = 0;

    const auto check = [&failures](bool passed, const std::string& description) {
        if (!passed) {
            std::cerr << "Failed: " << description << '\n';
            ++failures;
        }
    };

    check(!store.get("missing").has_value(), "missing key returns no value");
    check(!store.exists("missing"), "missing key does not exist");

    store.set("key", "first");
    check(store.get("key") == std::optional<std::string>{"first"},
          "set stores a value");
    check(store.exists("key"), "set key exists");

    store.set("key", "updated");
    check(store.get("key") == std::optional<std::string>{"updated"},
          "set overwrites an existing value");

    store.set("empty", "");
    check(store.get("empty") == std::optional<std::string>{""},
          "empty value is distinct from a missing key");

    store.erase("missing");
    check(store.get("key") == std::optional<std::string>{"updated"},
          "erasing a missing key leaves other entries unchanged");

    store.erase("key");
    check(!store.get("key").has_value(), "erased key returns no value");
    check(!store.exists("key"), "erased key does not exist");

    if (failures != 0) {
        std::cerr << failures << " key-value store test(s) failed\n";
        return 1;
    }

    std::cout << "All key-value store tests passed\n";
    return 0;
}
