#include "core/key_handler.hpp"

void 
core::KeyEventHandler::register_event_handler(
    KeyEvent event, std::function<void()> callback
) {
    if (_event_handler.find(event) != _event_handler.end())
    {
        _event_handler[event] = callback;
    } else {
        _event_handler.emplace(event, callback);
    }
}