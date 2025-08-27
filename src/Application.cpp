#include "Application.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <cmath>

Application::Application() 
    : window_(sf::VideoMode(DEFAULT_WIDTH, DEFAULT_HEIGHT), 
              "Meromorphic Collatz Explorer", 
              sf::Style::Default),
      view_bounds_(Complex(0.0, 0.0), 1.0, DEFAULT_WIDTH, DEFAULT_HEIGHT),
      needs_redraw_(true),
      is_dragging_(false),
      show_help_(false),
      show_grid_(false),
      show_axes_(false),
      is_interactive_mode_(false),
      last_render_time_(0.0f),
      frame_count_(0),
      fps_(0.0f),
      adjusting_param_a_(false),
      adjusting_param_m_(false) {
    
    std::cout << "=== APPLICATION CONSTRUCTOR START ===" << std::endl;
    
    // Test SFML window creation
    if (!window_.isOpen()) {
        std::cerr << "ERROR: SFML window failed to create!" << std::endl;
        return;
    }
    std::cout << "✓ SFML window created successfully" << std::endl;
    
    // Test basic Complex number operations
    try {
        std::cout << "Testing Complex number operations..." << std::endl;
        Complex test1(3.0, 0.0);
        Complex test2(2.0, 0.0);
        Complex test_result = test1 + test2;
        std::cout << "✓ Complex numbers working: " << test_result.to_string() << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "ERROR: Complex number test failed: " << e.what() << std::endl;
        return;
    }
    
    // Initialize fractal calculator with simple parameters first
    std::cout << "Initializing calculator..." << std::endl;
    try {
        calculator_ = std::make_unique<MeromorphicCollatz>(
            Complex(3.0, 0.0),  // param_a
            Complex(2.0, 0.0),  // param_m
            32,                 // Very low iterations for debugging
            10.0               // Low bailout for debugging
        );
        std::cout << "✓ Calculator initialized" << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "ERROR: Calculator initialization failed: " << e.what() << std::endl;
        return;
    }
    
    // Test a simple calculation
    try {
        std::cout << "Testing simple calculation..." << std::endl;
        Complex test_point(0.5, 0.5);
        IterationResult result = calculator_->iterate(test_point);
        std::cout << "✓ Simple calculation successful: escaped=" << result.escaped 
                  << ", iterations=" << result.iterations << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "ERROR: Simple calculation failed: " << e.what() << std::endl;
        return;
    }
    
    // Initialize renderer
    std::cout << "Initializing renderer..." << std::endl;
    try {
        renderer_ = std::make_unique<FractalRenderer>(DEFAULT_WIDTH, DEFAULT_HEIGHT);
        std::cout << "✓ Renderer created" << std::endl;
        
        renderer_->set_calculator(std::make_unique<MeromorphicCollatz>(*calculator_));
        std::cout << "✓ Calculator set on renderer" << std::endl;
        
        renderer_->set_color_function(FractalRenderer::create_smooth_coloring());
        std::cout << "✓ Color function set" << std::endl;
        
        // Use very fast settings for debugging
        FractalRenderer::RenderSettings debug_settings;
        debug_settings.tile_size = 64;           
        debug_settings.enable_antialiasing = false; 
        debug_settings.max_cache_tiles = 10;    
        renderer_->set_render_settings(debug_settings);
        std::cout << "✓ Render settings applied" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "ERROR: Renderer initialization failed: " << e.what() << std::endl;
        return;
    }
    
    window_.setVerticalSyncEnabled(true);
    std::cout << "=== APPLICATION CONSTRUCTOR COMPLETE ===" << std::endl;
}

Application::~Application() = default;

bool Application::initialize() {
    if (!load_font()) {
        std::cout << "Warning: Could not load font. UI text may not display properly.\n";
        // Continue anyway - the application can work without font
    }
    
    std::cout << "Meromorphic Collatz Explorer\n";
    std::cout << "============================\n";
    std::cout << "Initial parameters:\n";
    std::cout << calculator_->get_parameters_string() << "\n\n";
    std::cout << "Controls:\n";
    std::cout << "  Mouse: Click and drag to pan, wheel to zoom\n";
    std::cout << "  Arrow keys: Fine pan adjustment\n";
    std::cout << "  +/- keys: Zoom in/out\n";
    std::cout << "  A/S/D/F: Adjust parameter 'a' (real/imag +/-)\n";
    std::cout << "  Q/W/E/R: Adjust parameter 'm' (real/imag +/-)\n";
    std::cout << "  C: Cycle color schemes\n";
    std::cout << "  P/O: Increase/decrease precision\n";
    std::cout << "  Space: Reset view to origin\n";
    std::cout << "  I: Toggle iteration count\n";
    std::cout << "  H: Toggle help display\n";
    std::cout << "  Esc: Exit\n\n";
    
    update_window_title();
    return true;
}

void Application::run() {
    std::cout << "=== APPLICATION RUN START ===" << std::endl;
    
    // Force an initial render attempt
    std::cout << "Attempting initial render..." << std::endl;
    try {
        renderer_->render(view_bounds_);
        std::cout << "✓ Initial render completed" << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "ERROR: Initial render failed: " << e.what() << std::endl;
    }
    
    int frame_counter = 0;
    while (window_.isOpen()) {
        frame_counter++;
        
        // Add periodic debug output
        if (frame_counter % 60 == 1) {
            std::cout << "Frame " << frame_counter << " - Window open: " << window_.isOpen() << std::endl;
        }
        
        handle_events();
        
        // Update FPS counter
        frame_count_++;
        float elapsed = frame_clock_.getElapsedTime().asSeconds();
        if (elapsed >= 1.0f) {
            fps_ = frame_count_ / elapsed;
            frame_count_ = 0;
            frame_clock_.restart();
            std::cout << "FPS: " << fps_ << std::endl;
        }
        
        // Render fractal if needed
        if (needs_redraw_) {
            std::cout << "Rendering frame " << frame_counter << std::endl;
            sf::Clock render_clock;
            
            try {
                renderer_->render(view_bounds_);
                last_render_time_ = render_clock.getElapsedTime().asSeconds();
                needs_redraw_ = false;
                std::cout << "✓ Render successful in " << last_render_time_ << "s" << std::endl;
            } catch (const std::exception& e) {
                std::cerr << "ERROR: Render failed: " << e.what() << std::endl;
                needs_redraw_ = false; // Prevent infinite retry
            }
        }
        
        // Draw everything
        window_.clear(sf::Color::Black);
        
        try {
            // Draw fractal
            sf::Sprite fractal_sprite(renderer_->get_texture());
            window_.draw(fractal_sprite);
            
            // Draw UI overlay
            draw_ui();
            
        } catch (const std::exception& e) {
            std::cerr << "ERROR: Drawing failed: " << e.what() << std::endl;
            // Draw a simple test rectangle to verify SFML is working
            sf::RectangleShape test_rect(sf::Vector2f(200, 100));
            test_rect.setFillColor(sf::Color::Red);
            test_rect.setPosition(100, 100);
            window_.draw(test_rect);
        }
        
        window_.display();
        
        // Safety exit for debugging
        if (frame_counter > 1800) { // 30 seconds at 60fps
            std::cout << "Debug timeout - exiting" << std::endl;
            break;
        }
    }
    
    std::cout << "=== APPLICATION RUN END ===" << std::endl;
}

void Application::shutdown() {
    std::cout << "\nShutting down Meromorphic Collatz Explorer.\n";
    std::cout << "Final state:\n";
    std::cout << "  Center: " << view_bounds_.center.to_string(6) << "\n";
    std::cout << "  Zoom: " << view_bounds_.zoom << "\n";
    std::cout << "  " << calculator_->get_parameters_string() << "\n";
}

void Application::handle_events() {
    sf::Event event;
    while (window_.pollEvent(event)) {
        switch (event.type) {
            case sf::Event::Closed:
                window_.close();
                break;
                
            case sf::Event::Resized:
                handle_window_resize(event.size.width, event.size.height);
                break;
                
            case sf::Event::KeyPressed:
                handle_keyboard_input(event);
                break;
                
            case sf::Event::MouseButtonPressed:
            case sf::Event::MouseButtonReleased:
            case sf::Event::MouseMoved:
            case sf::Event::MouseWheelScrolled:
                handle_mouse_input(event);
                break;
                
            default:
                break;
        }
    }
}

void Application::handle_mouse_input(const sf::Event& event) {
    switch (event.type) {
        case sf::Event::MouseButtonPressed:
            if (event.mouseButton.button == sf::Mouse::Left) {
                is_dragging_ = true;
                last_mouse_pos_ = sf::Vector2i(event.mouseButton.x, event.mouseButton.y);
            }
            break;
            
        case sf::Event::MouseButtonReleased:
            if (event.mouseButton.button == sf::Mouse::Left) {
                is_dragging_ = false;
            }
            break;
            
        case sf::Event::MouseMoved:
            if (is_dragging_) {
                sf::Vector2i current_pos(event.mouseMove.x, event.mouseMove.y);
                sf::Vector2i delta = current_pos - last_mouse_pos_;
                pan_view(delta);
                last_mouse_pos_ = current_pos;
            }
            break;
            
        case sf::Event::MouseWheelScrolled:
            {
                sf::Vector2i mouse_pos(event.mouseWheelScroll.x, event.mouseWheelScroll.y);
                double factor = (event.mouseWheelScroll.delta > 0) ? ZOOM_FACTOR : 1.0 / ZOOM_FACTOR;
                zoom_at_point(mouse_pos, factor);
            }
            break;
            
        default:
            break;
    }
}

void Application::handle_keyboard_input(const sf::Event& event) {
    switch (event.key.code) {
        case sf::Keyboard::Escape:
            window_.close();
            break;
            
        case sf::Keyboard::Space:
            reset_view();
            break;
            
        case sf::Keyboard::H:
            show_help_ = !show_help_;
            break;
            
        case sf::Keyboard::C:
            cycle_color_scheme();
            break;
            
        case sf::Keyboard::P:
            increase_precision();
            break;
            
        case sf::Keyboard::O:
            decrease_precision();
            break;
            
        // Zoom controls
        case sf::Keyboard::Equal: // '+' key
        case sf::Keyboard::Add:
            view_bounds_.zoom *= ZOOM_FACTOR;
            needs_redraw_ = true;
            update_window_title();
            break;
            
        case sf::Keyboard::Hyphen: // '-' key
        case sf::Keyboard::Subtract:
            view_bounds_.zoom /= ZOOM_FACTOR;
            needs_redraw_ = true;
            update_window_title();
            break;
            
        // Pan controls
        case sf::Keyboard::Left:
            adjust_parameter_a(-PARAM_ADJUST_SPEED, 0.0);
            break;
            
        case sf::Keyboard::Right:
            adjust_parameter_a(PARAM_ADJUST_SPEED, 0.0);
            break;
            
        case sf::Keyboard::Up:
            adjust_parameter_a(0.0, PARAM_ADJUST_SPEED);
            break;
            
        case sf::Keyboard::Down:
            adjust_parameter_a(0.0, -PARAM_ADJUST_SPEED);
            break;
            
        // Parameter 'a' adjustment
        case sf::Keyboard::A:
            adjust_parameter_a(-PARAM_ADJUST_SPEED, 0.0);
            break;
            
        case sf::Keyboard::S:
            adjust_parameter_a(PARAM_ADJUST_SPEED, 0.0);
            break;
            
        case sf::Keyboard::D:
            adjust_parameter_a(0.0, -PARAM_ADJUST_SPEED);
            break;
            
        case sf::Keyboard::F:
            adjust_parameter_a(0.0, PARAM_ADJUST_SPEED);
            break;
            
        // Parameter 'm' adjustment
        case sf::Keyboard::Q:
            adjust_parameter_m(-PARAM_ADJUST_SPEED, 0.0);
            break;
            
        case sf::Keyboard::W:
            adjust_parameter_m(PARAM_ADJUST_SPEED, 0.0);
            break;
            
        case sf::Keyboard::E:
            adjust_parameter_m(0.0, -PARAM_ADJUST_SPEED);
            break;
            
        case sf::Keyboard::R:
            adjust_parameter_m(0.0, PARAM_ADJUST_SPEED);
            break;
            
        // Iteration controls
        case sf::Keyboard::I:
            {
                int current_iter = calculator_->max_iterations();
                int new_iter = (current_iter < 500) ? current_iter + 50 : 100;
                calculator_->set_max_iterations(new_iter);
                renderer_->set_calculator(std::make_unique<MeromorphicCollatz>(*calculator_));
                needs_redraw_ = true;
                std::cout << "Max iterations: " << new_iter << "\n";
                update_window_title();
            }
            break;
            
        default:
            break;
    }
}

void Application::handle_window_resize(int width, int height) {
    view_bounds_.width = width;
    view_bounds_.height = height;
    
    sf::FloatRect visibleArea(0, 0, width, height);
    window_.setView(sf::View(visibleArea));
    
    renderer_->resize(width, height);
    needs_redraw_ = true;
}

void Application::zoom_at_point(sf::Vector2i mouse_pos, double factor) {
    // Convert mouse position to complex coordinates
    Complex pre_zoom_point = view_bounds_.screen_to_complex(mouse_pos.x, mouse_pos.y);
    
    // Apply zoom
    view_bounds_.zoom *= factor;
    
    // Convert mouse position again after zoom
    Complex post_zoom_point = view_bounds_.screen_to_complex(mouse_pos.x, mouse_pos.y);
    
    // Adjust center to keep the mouse point stationary
    Complex center_adjustment = pre_zoom_point - post_zoom_point;
    view_bounds_.center = view_bounds_.center + center_adjustment;
    
    needs_redraw_ = true;
    update_window_title();
}

void Application::pan_view(sf::Vector2i delta) {
    double world_w = view_bounds_.world_width();
    double world_h = view_bounds_.world_height();
    
    double delta_real = -delta.x * world_w / view_bounds_.width;
    double delta_imag = delta.y * world_h / view_bounds_.height;
    
    Complex pan_adjustment(delta_real, delta_imag);
    view_bounds_.center = view_bounds_.center + pan_adjustment;
    
    needs_redraw_ = true;
}

void Application::adjust_parameter_a(double delta_real, double delta_imag) {
    Complex current_a = calculator_->param_a();
    Complex new_a(
        current_a.real_as_double() + delta_real,
        current_a.imag_as_double() + delta_imag
    );
    
    calculator_->set_param_a(new_a);
    renderer_->set_calculator(std::make_unique<MeromorphicCollatz>(*calculator_));
    needs_redraw_ = true;
    
    std::cout << "Parameter a: " << new_a.to_string(4) << "\n";
    update_window_title();
}

void Application::adjust_parameter_m(double delta_real, double delta_imag) {
    Complex current_m = calculator_->param_m();
    Complex new_m(
        current_m.real_as_double() + delta_real,
        current_m.imag_as_double() + delta_imag
    );
    
    calculator_->set_param_m(new_m);
    renderer_->set_calculator(std::make_unique<MeromorphicCollatz>(*calculator_));
    needs_redraw_ = true;
    
    std::cout << "Parameter m: " << new_m.to_string(4) << "\n";
    update_window_title();
}

void Application::reset_view() {
    view_bounds_.center = Complex(0.0, 0.0);
    view_bounds_.zoom = 1.0;
    needs_redraw_ = true;
    update_window_title();
    std::cout << "View reset to origin\n";
}

void Application::cycle_color_scheme() {
    static int color_scheme = 0;
    color_scheme = (color_scheme + 1) % 3;
    
    switch (color_scheme) {
        case 0:
            renderer_->set_color_function(FractalRenderer::create_smooth_coloring());
            std::cout << "Color scheme: Smooth gradient\n";
            break;
        case 1:
            renderer_->set_color_function(FractalRenderer::create_classic_coloring());
            std::cout << "Color scheme: Classic HSV\n";
            break;
        case 2:
            renderer_->set_color_function(FractalRenderer::create_interior_exterior_coloring());
            std::cout << "Color scheme: Interior/Exterior\n";
            break;
    }
    
    needs_redraw_ = true;
}

void Application::increase_precision() {
    mpfr_prec_t current_prec = Complex::get_default_precision();
    mpfr_prec_t new_prec = std::min(static_cast<mpfr_prec_t>(1024), current_prec * 2);
    
    Complex::set_default_precision(new_prec);
    
    // Update existing parameters with new precision
    Complex new_a(calculator_->param_a().real_as_double(), 
                  calculator_->param_a().imag_as_double(), new_prec);
    Complex new_m(calculator_->param_m().real_as_double(),
                  calculator_->param_m().imag_as_double(), new_prec);
    
    calculator_->set_param_a(new_a);
    calculator_->set_param_m(new_m);
    renderer_->set_calculator(std::make_unique<MeromorphicCollatz>(*calculator_));
    needs_redraw_ = true;
    
    std::cout << "Precision increased to " << new_prec << " bits\n";
}

void Application::decrease_precision() {
    mpfr_prec_t current_prec = Complex::get_default_precision();
    mpfr_prec_t new_prec = std::max(static_cast<mpfr_prec_t>(64), current_prec / 2);
    
    Complex::set_default_precision(new_prec);
    
    Complex new_a(calculator_->param_a().real_as_double(), 
                  calculator_->param_a().imag_as_double(), new_prec);
    Complex new_m(calculator_->param_m().real_as_double(),
                  calculator_->param_m().imag_as_double(), new_prec);
    
    calculator_->set_param_a(new_a);
    calculator_->set_param_m(new_m);
    renderer_->set_calculator(std::make_unique<MeromorphicCollatz>(*calculator_));
    needs_redraw_ = true;
    
    std::cout << "Precision decreased to " << new_prec << " bits\n";
}

void Application::draw_ui() {
    if (!font_.getInfo().family.empty()) {
        draw_performance_info();
        draw_parameter_info();
        if (show_help_) {
            draw_help_text();
        }
    }
}

void Application::draw_performance_info() {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(1);
    oss << "FPS: " << fps_ << "  |  ";
    oss << "Render: " << (last_render_time_ * 1000) << "ms  |  ";
    oss << "Cache: " << renderer_->get_cache_size() << " tiles";
    
    sf::Text perf_text(oss.str(), font_, 16);
    perf_text.setFillColor(sf::Color::White);
    perf_text.setPosition(10, 10);
    window_.draw(perf_text);
}

void Application::draw_parameter_info() {
    std::ostringstream oss;
    oss << "Center: " << view_bounds_.center.to_string(4) << "\n";
    oss << "Zoom: " << std::scientific << std::setprecision(2) << view_bounds_.zoom << "\n";
    oss << "a = " << calculator_->param_a().to_string(4) << "\n";
    oss << "m = " << calculator_->param_m().to_string(4) << "\n";
    oss << "Iterations: " << calculator_->max_iterations() << "\n";
    oss << "Precision: " << Complex::get_default_precision() << " bits";
    
    sf::Text param_text(oss.str(), font_, 14);
    param_text.setFillColor(sf::Color::Yellow);
    param_text.setPosition(10, view_bounds_.height - 160);
    window_.draw(param_text);
}

void Application::draw_help_text() {
    const std::string help_text = 
        "HELP (H to toggle)\n"
        "=================\n"
        "Mouse: Pan/Zoom\n"
        "A/S/D/F: Adjust 'a' parameter\n"
        "Q/W/E/R: Adjust 'm' parameter\n"
        "+/- : Zoom in/out\n"
        "Space: Reset view\n"
        "C: Cycle colors\n"
        "P/O: Precision up/down\n"
        "I: Change iterations\n"
        "ESC: Exit";
    
    sf::Text help(help_text, font_, 14);
    help.setFillColor(sf::Color::Green);
    help.setPosition(view_bounds_.width - 250, 50);
    window_.draw(help);
}

void Application::update_window_title() {
    std::ostringstream oss;
    oss << "Meromorphic Collatz Explorer - ";
    oss << "Zoom: " << std::scientific << std::setprecision(1) << view_bounds_.zoom;
    oss << " | a=" << calculator_->param_a().to_string(2);
    oss << " | m=" << calculator_->param_m().to_string(2);
    
    window_.setTitle(oss.str());
}

bool Application::load_font() {
    // Try to load a system font - this is platform dependent
    // On most systems, we can try some common font paths
    const std::vector<std::string> font_paths = {
        "C:/Windows/Fonts/arial.ttf",           // Windows
        "/System/Library/Fonts/Arial.ttf",     // macOS  
        "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf", // Linux
        "/usr/share/fonts/TTF/arial.ttf",      // Arch Linux
        "assets/fonts/arial.ttf"               // Local assets folder
    };
    
    for (const auto& path : font_paths) {
        if (font_.loadFromFile(path)) {
            return true;
        }
    }
    
    // If no font file found, the application will still work but without text
    return false;
}

// Configuration methods
void Application::set_initial_parameters(const Complex& param_a, const Complex& param_m) {
    calculator_->set_param_a(param_a);
    calculator_->set_param_m(param_m);
    renderer_->set_calculator(std::make_unique<MeromorphicCollatz>(*calculator_));
    needs_redraw_ = true;
}

void Application::set_initial_view(const Complex& center, double zoom) {
    view_bounds_.center = center;
    view_bounds_.zoom = zoom;
    needs_redraw_ = true;
}

void Application::set_window_size(int width, int height) {
    window_.setSize(sf::Vector2u(width, height));
    view_bounds_.width = width;
    view_bounds_.height = height;
    renderer_->resize(width, height);
    needs_redraw_ = true;
}