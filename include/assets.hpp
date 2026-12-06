#ifndef ASSET_HPP
#define ASSET_HPP

#include <memory>
#include <string>
#include <unordered_map>

template <typename T>
struct Assets {
    T* add(const std::string& name, std::unique_ptr<T> asset) {
        auto it = assets.find(name);
        if (it != assets.end())
            return nullptr;
        assets[name] = std::move(asset);
        return assets[name].get();
    }
    T* get(const std::string& name) {
        auto it = assets.find(name);
        if (it == assets.end())
            return nullptr;
        return it->second.get();
    }
    T* emplace(const std::string& name, std::unique_ptr<T> asset) {
        assets[name] = std::move(asset);
        return assets[name].get();
    }
    bool has(const std::string& name) {
        return assets.contains(name);
    }
    void remove(const std::string& name) {
        assets.erase(name);
    }

    std::unordered_map<std::string, std::unique_ptr<T>> assets;
};

#endif
