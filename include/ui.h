#ifndef UI_H
#define UI_H

// ANSI ÃC¦â±±¨î½X
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define CYAN    "\033[36m"
#define RESET   "\033[0m"

void ui_menu(void);
void ui_success(const char* message);
void ui_error(const char* message);
void ui_warning(const char* message);

#endif
