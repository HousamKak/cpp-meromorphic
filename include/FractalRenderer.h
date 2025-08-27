#pragma once

#include "Complex.h"
#include "MeromorphicCollatz.h"
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include <functional>

/**
 * View bounds for the complex plane
 */
struct ViewBounds {
    Complex center;         // Center of the view
    double zoom;           // Zoom level (higher = more zoomed in)
    int width, height;     // Pixel dimensions
    
    ViewBounds(const Complex& c = Complex(0.0, 0.0), double z = 1.0, int w = 800, int h = 600)
        : center(c), zoom(z), width(w), height(h) {}
    
    // Convert screen coordinates to complex plane coordinates
    Complex screen_to_complex(int screen_x, int screen_y) const;
    
    // Get world bounds
    double world_width() const { return 4.0 / zoom; }
    double world_height() const { return (4.0 * height / width) / zoom; }
};

/**
 * Color mapping function type
 */
using ColorFunction = std::function<sf::Color(const IterationResult&)>;

/**
 * Tile-based fractal renderer with caching
 */
class FractalRenderer {
public:
    struct RenderSettings {
        int tile_size = 64;              // Size of render tiles
        int max_cache_tiles = 200;       // Maximum cached tiles
        bool enable_antialiasing = true; // 2x2 supersampling
        bool multithreaded = true;       // Use multiple threads
        
        RenderSettings() = default;
    };

private:
    struct TileKey {
        int tile_x, tile_y;
        Complex param_a, param_m;
        double zoom;
        size_t settings_hash;
        
        bool operator==(const TileKey& other) const;
        size_t hash() const;
    };
    
    struct TileKeyHash {
        size_t operator()(const TileKey& key) const { return key.hash(); }
    };
    
    struct CachedTile {
        std::vector<sf::Uint8> pixel_data;
        int width, height;
        sf::Texture texture;
        
        CachedTile(int w, int h);
    };

    // Core components
    std::unique_ptr<MeromorphicCollatz> calculator_;
    RenderSettings settings_;
    
    // Caching system
    std::unordered_map<TileKey, std::unique_ptr<CachedTile>, TileKeyHash> tile_cache_;
    std::vector<TileKey> cache_lru_order_;
    
    // Color mapping
    ColorFunction color_function_;
    
    // Rendering state
    sf::RenderTexture render_texture_;
    bool render_texture_valid_;
    
    // Helper functions
    void evict_old_tiles();
    std::unique_ptr<CachedTile> render_tile(const TileKey& key, const ViewBounds& bounds);
    void render_tile_pixels(CachedTile& tile, const ViewBounds& tile_bounds, const TileKey& key);
    sf::Color apply_antialiasing(const Complex& center_point, double pixel_size);
    
public:
    FractalRenderer(int width = 800, int height = 600);
    ~FractalRenderer();
    
    // Configuration
    void set_calculator(std::unique_ptr<MeromorphicCollatz> calculator);
    void set_render_settings(const RenderSettings& settings);
    void set_color_function(ColorFunction color_fn);
    
    // Rendering
    void render(const ViewBounds& bounds);
    void render_progressive(const ViewBounds& bounds, std::function<void(float)> progress_callback = nullptr);
    
    // Access rendered result
    const sf::Texture& get_texture() const { return render_texture_.getTexture(); }
    
    // Cache management
    void clear_cache();
    size_t get_cache_size() const { return tile_cache_.size(); }
    
    // Resize handling
    void resize(int width, int height);
    
    // Utility
    void save_to_file(const std::string& filename) const;
    
    // Built-in color functions
    static ColorFunction create_classic_coloring();
    static ColorFunction create_smooth_coloring();
    static ColorFunction create_interior_exterior_coloring();
};

#include <unordered_map>