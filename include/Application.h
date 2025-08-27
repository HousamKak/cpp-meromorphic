#pragma once

#include "Complex.h"
#include "MeromorphicCollatz.h"
#include "FractalRenderer.h"
#include <SFML/Graphics.hpp>
#include <memory>

/**
 * Main application class handling user interface and interaction
 */
class Application {
private:
    // Window and rendering
    sf::RenderWindow window_;
    std::unique_ptr<FractalRenderer> renderer_;
    ViewBounds view_bounds_;
    
    // Fractal computation
    std::unique_ptr<MeromorphicCollatz> calculator_;
    
    // UI state
    bool needs_redraw_;
    bool is_dragging_;
    sf::Vector2i last_mouse_pos_;
    bool show_help_;
    bool show_grid_;
    bool show_axes_;
    bool is_interactive_mode_;
    sf::Font font_;
    
    // Performance tracking
    sf::Clock frame_clock_;
    float last_render_time_;
    int frame_count_;
    float fps_;
    
    // Parameter adjustment
    bool adjusting_param_a_;
    bool adjusting_param_m_;
    
    // Constants
    static constexpr int DEFAULT_WIDTH = 1200;
    static constexpr int DEFAULT_HEIGHT = 800;
    static constexpr double ZOOM_FACTOR = 1.5;
    static constexpr double PAN_SPEED = 0.1;
    static constexpr double PARAM_ADJUST_SPEED = 0.1;
    
    // Event handling
    void handle_events();
    void handle_mouse_input(const sf::Event& event);
    void handle_keyboard_input(const sf::Event& event);
    void handle_window_resize(int width, int height);
    
    // UI rendering
    void draw_ui();
    void draw_help_text();
    void draw_parameter_info();
    void draw_performance_info();
    
    // Interaction helpers
    void zoom_at_point(sf::Vector2i mouse_pos, double factor);
    void pan_view(sf::Vector2i delta);
    void adjust_parameter_a(double delta_real, double delta_imag);
    void adjust_parameter_m(double delta_real, double delta_imag);
    void reset_view();
    void cycle_color_scheme();
    void increase_precision();
    void decrease_precision();
    
    // Utility
    void update_window_title();
    void save_current_view();
    bool load_font();

public:
    Application();
    ~Application();
    
    // Main application lifecycle
    bool initialize();
    void run();
    void shutdown();
    
    // Configuration
    void set_initial_parameters(const Complex& param_a, const Complex& param_m);
    void set_initial_view(const Complex& center, double zoom);
    void set_window_size(int width, int height);
};