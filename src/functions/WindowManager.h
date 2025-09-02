#ifndef WINDOW_MANAGER_H
#define WINDOW_MANAGER_H

#include <X11/Xlib.h>
#include <X11/Xatom.h>
#include <vector>
#include <string>

struct WindowInfo {
    Window window;
    std::string title;
    int x, y, width, height;
    bool isActive;
};

class WindowManager {
public:
    WindowManager();
    ~WindowManager();

    bool initialize();
    std::vector<WindowInfo> getVisibleWindows();
    bool moveWindow(Window window, int x,int y);
    bool resizeWindow(Window window, int width, int height);
    Window getActiveWindow();
    bool activateWindow(Window window);
    std::string getWindowTitle(Window window);

private:
    Display* display_;
    Window root_;
    int screen_;

    bool isWindowVisible(Window window);
    void getWindowGeometry(Window window, int& x, int& y, int& width, int& height);
};



#endif