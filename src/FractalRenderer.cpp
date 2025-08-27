#include "FractalRenderer.h"
#include <iostream>
#include <thread>
#include <algorithm>
#include <cmath>
#include <chrono>

// ViewBounds implementation
Complex ViewBounds::screen_to_complex(int screen_x, int screen_y) const {
    double world_w = world_width();
    double world_h = world_height();
    
    double real = center.real_as_double() - world_w/2 + (screen_x * world_w) / width;
    double imag = center.imag_as_double() + world_h/2 - (screen_y * world_h) / height;
    
    return Complex(real, imag, center.precision());
}

// TileKey implementation
bool FractalRenderer::TileKey::operator==(const TileKey& other) const {
    const double eps = 1e-10;
    return tile_x == other.tile_x && 
           tile_y == other.tile_y &&
           std::abs(param_a.real_as_double() - other.param_a.real_as_double()) < eps &&
           std::abs(param_a.imag_as_double() - other.param_a.imag_as_double()) < eps &&
           std::abs(param_m.real_as_double() - other.param_m.real_as_double()) < eps &&
           std::abs(param_m.imag_as_double() - other.param_m.imag_as_double()) < eps &&
           std::abs(zoom - other.zoom) < eps * zoom &&
           settings_hash == other.settings_hash;
}

size_t FractalRenderer::TileKey::hash() const {
    size_t h1 = std::hash<int>{}(tile_x);
    size_t h2 = std::hash<int>{}(tile_y);
    size_t h3 = std::hash<double>{}(param_a.real_as_double());
    size_t h4 = std::hash<double>{}(param_a.imag_as_double());
    size_t h5 = std::hash<double>{}(param_m.real_as_double());
    size_t h6 = std::hash<double>{}(param_m.imag_as_double());
    size_t h7 = std::hash<double>{}(zoom);
    size_t h8 = settings_hash;
    
    return h1 ^ (h2 << 1) ^ (h3 << 2) ^ (h4 << 3) ^ 
           (h5 << 4) ^ (h6 << 5) ^ (h7 << 6) ^ (h8 << 7);
}

// CachedTile implementation
FractalRenderer::CachedTile::CachedTile(int w, int h) 
    : width(w), height(h) {
    pixel_data.resize(width * height * 4); // RGBA
    texture.create(width, height);
}

// FractalRenderer implementation
FractalRenderer::FractalRenderer(int width, int height) 
    : render_texture_valid_(false) {
    render_texture_.create(width, height);
    
    // Initialize with default calculator
    calculator_ = std::make_unique<MeromorphicCollatz>();
    
    // Set default color function
    color_function_ = create_smooth_coloring();
}

FractalRenderer::~FractalRenderer() = default;

void FractalRenderer::set_calculator(std::unique_ptr<MeromorphicCollatz> calculator) {
    calculator_ = std::move(calculator);
    clear_cache(); // Parameters changed, invalidate cache
}

void FractalRenderer::set_render_settings(const RenderSettings& settings) {
    settings_ = settings;
    clear_cache(); // Settings changed, invalidate cache
}

void FractalRenderer::set_color_function(ColorFunction color_fn) {
    color_function_ = std::move(color_fn);
    clear_cache(); // Color function changed, invalidate cache
}

void FractalRenderer::render(const ViewBounds& bounds) {
    if (!calculator_) return;
    
    std::cout << "Starting render with bounds: center=" << bounds.center.to_string() 
              << ", zoom=" << bounds.zoom << ", size=" << bounds.width << "x" << bounds.height << std::endl;
    
    // Calculate number of tiles needed
    int tiles_x = (bounds.width + settings_.tile_size - 1) / settings_.tile_size;
    int tiles_y = (bounds.height + settings_.tile_size - 1) / settings_.tile_size;
    
    std::cout << "Rendering " << tiles_x << "x" << tiles_y << " = " << (tiles_x * tiles_y) 
              << " tiles of size " << settings_.tile_size << std::endl;
    
    // Clear render texture
    render_texture_.clear(sf::Color::Black);
    
    // Create settings hash for cache key
    size_t settings_hash = std::hash<int>{}(settings_.tile_size) ^
                          (std::hash<bool>{}(settings_.enable_antialiasing) << 1) ^
                          (std::hash<int>{}(calculator_->max_iterations()) << 2);
    
    auto render_start = std::chrono::high_resolution_clock::now();
    const auto total_timeout = std::chrono::seconds(30); // 30 second total timeout
    
    // Render all tiles
    int tiles_processed = 0;
    for (int tile_y = 0; tile_y < tiles_y; ++tile_y) {
        for (int tile_x = 0; tile_x < tiles_x; ++tile_x) {
            // Check total timeout
            auto current_time = std::chrono::high_resolution_clock::now();
            if (current_time - render_start > total_timeout) {
                std::cout << "ERROR: Total render timeout after processing " 
                          << tiles_processed << "/" << (tiles_x * tiles_y) << " tiles" << std::endl;
                render_texture_.display();
                render_texture_valid_ = true;
                return;
            }
            
            // Create tile key
            TileKey key;
            key.tile_x = tile_x;
            key.tile_y = tile_y;
            key.param_a = calculator_->param_a();
            key.param_m = calculator_->param_m();
            key.zoom = bounds.zoom;
            key.settings_hash = settings_hash;
            
            // Check cache first
            std::unique_ptr<CachedTile> tile;
            auto cache_it = tile_cache_.find(key);
            if (cache_it != tile_cache_.end()) {
                std::cout << "Cache hit for tile (" << tile_x << "," << tile_y << ")" << std::endl;
                tile = std::move(cache_it->second);
                tile_cache_.erase(cache_it);
                
                // Update LRU order
                auto lru_it = std::find(cache_lru_order_.begin(), cache_lru_order_.end(), key);
                if (lru_it != cache_lru_order_.end()) {
                    cache_lru_order_.erase(lru_it);
                }
                cache_lru_order_.push_back(key);
            } else {
                std::cout << "Rendering new tile (" << tile_x << "," << tile_y << ")..." << std::endl;
                // Render new tile
                tile = render_tile(key, bounds);
            }
            
            if (tile) {
                // Draw tile to render texture
                sf::Sprite sprite(tile->texture);
                sprite.setPosition(tile_x * settings_.tile_size, tile_y * settings_.tile_size);
                render_texture_.draw(sprite);
                
                // Store in cache
                tile_cache_[key] = std::move(tile);
                cache_lru_order_.push_back(key);
            }
            
            tiles_processed++;
            
            // Yield control every few tiles (like JavaScript does)
            if (tiles_processed % 4 == 0) {
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
            }
        }
    }
    
    render_texture_.display();
    render_texture_valid_ = true;
    
    auto render_end = std::chrono::high_resolution_clock::now();
    auto total_duration = std::chrono::duration_cast<std::chrono::milliseconds>(render_end - render_start);
    std::cout << "✓ Render completed in " << total_duration.count() << "ms" << std::endl;
    
    // Clean up cache if needed
    evict_old_tiles();
}

void FractalRenderer::render_progressive(const ViewBounds& bounds, 
                                       std::function<void(float)> progress_callback) {
    if (!calculator_) return;
    
    int tiles_x = (bounds.width + settings_.tile_size - 1) / settings_.tile_size;
    int tiles_y = (bounds.height + settings_.tile_size - 1) / settings_.tile_size;
    int total_tiles = tiles_x * tiles_y;
    int completed_tiles = 0;
    
    render_texture_.clear(sf::Color::Black);
    
    size_t settings_hash = std::hash<int>{}(settings_.tile_size) ^
                          (std::hash<bool>{}(settings_.enable_antialiasing) << 1) ^
                          (std::hash<int>{}(calculator_->max_iterations()) << 2);
    
    // Render tiles with progress updates
    for (int tile_y = 0; tile_y < tiles_y; ++tile_y) {
        for (int tile_x = 0; tile_x < tiles_x; ++tile_x) {
            TileKey key;
            key.tile_x = tile_x;
            key.tile_y = tile_y;
            key.param_a = calculator_->param_a();
            key.param_m = calculator_->param_m();
            key.zoom = bounds.zoom;
            key.settings_hash = settings_hash;
            
            std::unique_ptr<CachedTile> tile;
            auto cache_it = tile_cache_.find(key);
            if (cache_it != tile_cache_.end()) {
                tile = std::move(cache_it->second);
                tile_cache_.erase(cache_it);
            } else {
                tile = render_tile(key, bounds);
            }
            
            if (tile) {
                sf::Sprite sprite(tile->texture);
                sprite.setPosition(tile_x * settings_.tile_size, tile_y * settings_.tile_size);
                render_texture_.draw(sprite);
                
                tile_cache_[key] = std::move(tile);
                cache_lru_order_.push_back(key);
            }
            
            completed_tiles++;
            if (progress_callback) {
                progress_callback(static_cast<float>(completed_tiles) / total_tiles);
            }
            
            // Update display periodically
            if (completed_tiles % 4 == 0) {
                render_texture_.display();
            }
        }
    }
    
    render_texture_.display();
    render_texture_valid_ = true;
    evict_old_tiles();
}

std::unique_ptr<FractalRenderer::CachedTile> FractalRenderer::render_tile(
    const TileKey& key, const ViewBounds& bounds) {
    
    // Calculate tile bounds in world coordinates
    double world_w = bounds.world_width();
    double world_h = bounds.world_height();
    
    double tile_world_w = world_w * settings_.tile_size / bounds.width;
    double tile_world_h = world_h * settings_.tile_size / bounds.height;
    
    double tile_left = bounds.center.real_as_double() - world_w/2 + 
                      key.tile_x * tile_world_w;
    double tile_top = bounds.center.imag_as_double() + world_h/2 - 
                     key.tile_y * tile_world_h;
    
    ViewBounds tile_bounds(
        Complex(tile_left + tile_world_w/2, tile_top - tile_world_h/2),
        bounds.zoom,
        settings_.tile_size,
        settings_.tile_size
    );
    
    auto tile = std::make_unique<CachedTile>(settings_.tile_size, settings_.tile_size);
    render_tile_pixels(*tile, tile_bounds, key);
    
    return tile;
}

void FractalRenderer::render_tile_pixels(CachedTile& tile, const ViewBounds& tile_bounds, const TileKey& key) {
    const int width = tile.width;
    const int height = tile.height;
    
    std::cout << "Rendering tile at (" << key.tile_x << "," << key.tile_y << ") size " << width << "x" << height << std::endl;
    
    auto start_time = std::chrono::high_resolution_clock::now();
    const auto timeout_duration = std::chrono::milliseconds(5000); // 5 second timeout per tile
    
    // Render each pixel
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            // Check for timeout every 10 pixels
            if ((y * width + x) % 10 == 0) {
                auto current_time = std::chrono::high_resolution_clock::now();
                if (current_time - start_time > timeout_duration) {
                    std::cout << "WARNING: Tile rendering timeout, filling remaining with black" << std::endl;
                    // Fill remaining pixels with black and exit
                    for (int ry = y; ry < height; ++ry) {
                        for (int rx = (ry == y) ? x : 0; rx < width; ++rx) {
                            int pixel_idx = (ry * width + rx) * 4;
                            tile.pixel_data[pixel_idx + 0] = 0;
                            tile.pixel_data[pixel_idx + 1] = 0;
                            tile.pixel_data[pixel_idx + 2] = 0;
                            tile.pixel_data[pixel_idx + 3] = 255;
                        }
                    }
                    tile.texture.update(tile.pixel_data.data());
                    return;
                }
            }
            
            sf::Color pixel_color;
            
            try {
                if (settings_.enable_antialiasing) {
                    // 2x2 supersampling
                    sf::Color colors[4];
                    for (int sy = 0; sy < 2; ++sy) {
                        for (int sx = 0; sx < 2; ++sx) {
                            Complex point = tile_bounds.screen_to_complex(
                                x * 2 + sx, y * 2 + sy);
                            IterationResult result = calculator_->iterate(point);
                            colors[sy * 2 + sx] = color_function_(result);
                        }
                    }
                    
                    // Average the colors
                    int r = (colors[0].r + colors[1].r + colors[2].r + colors[3].r) / 4;
                    int g = (colors[0].g + colors[1].g + colors[2].g + colors[3].g) / 4;
                    int b = (colors[0].b + colors[1].b + colors[2].b + colors[3].b) / 4;
                    pixel_color = sf::Color(r, g, b);
                } else {
                    // Single sample per pixel
                    Complex point = tile_bounds.screen_to_complex(x, y);
                    IterationResult result = calculator_->iterate(point);
                    pixel_color = color_function_(result);
                }
            } catch (const std::exception& e) {
                std::cerr << "Error computing pixel (" << x << "," << y << "): " << e.what() << std::endl;
                pixel_color = sf::Color::Red; // Error color
            }
            
            // Store pixel in buffer
            int pixel_idx = (y * width + x) * 4;
            tile.pixel_data[pixel_idx + 0] = pixel_color.r;
            tile.pixel_data[pixel_idx + 1] = pixel_color.g;
            tile.pixel_data[pixel_idx + 2] = pixel_color.b;
            tile.pixel_data[pixel_idx + 3] = pixel_color.a;
        }
    }
    
    // Update texture
    tile.texture.update(tile.pixel_data.data());
    
    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
    std::cout << "✓ Tile (" << key.tile_x << "," << key.tile_y << ") completed in " << duration.count() << "ms" << std::endl;
}

void FractalRenderer::evict_old_tiles() {
    while (tile_cache_.size() > settings_.max_cache_tiles) {
        if (cache_lru_order_.empty()) break;
        
        TileKey oldest_key = cache_lru_order_.front();
        cache_lru_order_.erase(cache_lru_order_.begin());
        tile_cache_.erase(oldest_key);
    }
}

void FractalRenderer::clear_cache() {
    tile_cache_.clear();
    cache_lru_order_.clear();
}

void FractalRenderer::resize(int width, int height) {
    render_texture_.create(width, height);
    render_texture_valid_ = false;
}

void FractalRenderer::save_to_file(const std::string& filename) const {
    if (render_texture_valid_) {
        render_texture_.getTexture().copyToImage().saveToFile(filename);
    }
}

// Built-in color functions
ColorFunction FractalRenderer::create_classic_coloring() {
    return [](const IterationResult& result) -> sf::Color {
        if (!result.escaped) {
            return sf::Color::Black;
        }
        
        // Classic HSV-based coloring
        float hue = std::fmod(result.smooth_value * 8.0f, 360.0f);
        float saturation = 0.8f;
        float value = 0.9f;
        
        // Convert HSV to RGB
        float c = value * saturation;
        float x = c * (1.0f - std::abs(std::fmod(hue / 60.0f, 2.0f) - 1.0f));
        float m = value - c;
        
        float r, g, b;
        if (hue < 60) { r = c; g = x; b = 0; }
        else if (hue < 120) { r = x; g = c; b = 0; }
        else if (hue < 180) { r = 0; g = c; b = x; }
        else if (hue < 240) { r = 0; g = x; b = c; }
        else if (hue < 300) { r = x; g = 0; b = c; }
        else { r = c; g = 0; b = x; }
        
        r = (r + m) * 255;
        g = (g + m) * 255;
        b = (b + m) * 255;
        
        return sf::Color(
            std::min(255, std::max(0, static_cast<int>(r))),
            std::min(255, std::max(0, static_cast<int>(g))),
            std::min(255, std::max(0, static_cast<int>(b)))
        );
    };
}

ColorFunction FractalRenderer::create_smooth_coloring() {
    return [](const IterationResult& result) -> sf::Color {
        if (!result.escaped) {
            return sf::Color(5, 10, 25); // Dark blue for interior
        }
        
        // Smooth gradient based on iteration count
        float t = result.smooth_value / 100.0f;
        t = std::min(1.0f, std::max(0.0f, t));
        
        // Create gradient from dark blue through purple to bright yellow
        float r, g, b;
        if (t < 0.5f) {
            float local_t = t * 2.0f;
            r = 0.1f + local_t * 0.4f;
            g = 0.0f + local_t * 0.2f;
            b = 0.3f + local_t * 0.5f;
        } else {
            float local_t = (t - 0.5f) * 2.0f;
            r = 0.5f + local_t * 0.5f;
            g = 0.2f + local_t * 0.8f;
            b = 0.8f - local_t * 0.6f;
        }
        
        return sf::Color(
            static_cast<sf::Uint8>(r * 255),
            static_cast<sf::Uint8>(g * 255),
            static_cast<sf::Uint8>(b * 255)
        );
    };
}

ColorFunction FractalRenderer::create_interior_exterior_coloring() {
    return [](const IterationResult& result) -> sf::Color {
        if (!result.escaped) {
            return sf::Color::Black;
        }
        
        // Simple two-tone coloring
        if (result.iterations < 50) {
            return sf::Color::Red;
        } else if (result.iterations < 100) {
            return sf::Color::Yellow;
        } else {
            return sf::Color::White;
        }
    };
}