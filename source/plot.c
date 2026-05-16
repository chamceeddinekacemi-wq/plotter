#include <stdio.h>
#include <string.h>
#include <SDL2/SDL.h>
#include "tinyexpr.h"

#define width 900
#define height 600
#define X_SCALE_FACTOR 40.0
#define Y_SCALE_FACTOR 40.0
double x_value;

void draw_at_coordinate(SDL_Surface *psurface,SDL_Rect *prect,Uint32 color);
te_expr *handle_parsing(char *function_input);
double evaluate_y_value(te_expr *expression,double x);
void print_allowed_expressions();

void draw_grid(SDL_Surface *psurface){
    Uint32 color = 0x151515;
    SDL_Rect rectx = (SDL_Rect){-width/2,0,width,2};
    SDL_Rect recty = (SDL_Rect){0,height/2,2,height};
    draw_at_coordinate(psurface,&rectx,color);
    draw_at_coordinate(psurface,&recty,color);
}

void draw_at_coordinate(SDL_Surface *psurface,SDL_Rect *prect,Uint32 color){
     int x_grid = width / 2 + prect->x;
     int y_grid = height / 2 - prect->y;
     if (x_grid < 0 || x_grid >= width || y_grid < 0 || y_grid >= height)
     return;
     SDL_Rect shifted_rect = (SDL_Rect){x_grid,y_grid,prect->w,prect->h};
     SDL_FillRect(psurface,&shifted_rect,color);
}
te_expr *handle_parsing(char *function_input){
    int error;
    te_variable vars[] = {{"x",&x_value,TE_VARIABLE,0}};
    te_expr *expression = te_compile(function_input,vars,1,&error);
    if (!expression) {
        printf("Parse error at position %d\n",error);
        return NULL;
    }
    return expression;
}
double evaluate_y_value(te_expr *expression,double x){
    x_value = x;
    return te_eval(expression);
}
void print_allowed_expressions(){
    printf("Allowed math expressions:\n");
    printf("- Use x as the variable\n");
    printf("- Operators: +  -  *  /  ^  %%\n");
    printf("- Parentheses: ( )\n");
    printf("- Examples: x, x^2, 2*x+5, sin(x), sqrt(x), x^3-4*x\n");
    printf("- Functions: sin(x), cos(x), tan(x), sqrt(x), log(x), ln(x), abs(x)\n");
    printf("\n");
}
int main() {
    char function_input[256];
    print_allowed_expressions();
    printf("Enter f(x): ");
    if (!fgets(function_input,sizeof(function_input),stdin)) {
        printf("Input error\n");
        return 1;
    }
    function_input[strcspn(function_input,"\n")] = '\0';
    te_expr *expression = handle_parsing(function_input);
    if (!expression) {
        return 1;
    }
    // 1. Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        printf("SDL_Init error: %s\n", SDL_GetError());
        te_free(expression);
        return 1;
    }

    // 2. Create window
    SDL_Window *pwindow = SDL_CreateWindow(
        "math expression plotter",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        width,
        height,
        0
    );
    if (!pwindow) {
        printf("Window error: %s\n", SDL_GetError());
        SDL_Quit();
        te_free(expression);
        return 1;
    }
    SDL_Surface *psurface = SDL_GetWindowSurface(pwindow);
    //SDL_Rect rect = (SDL_Rect){50,50,50,50};
    //Uint32 color = 0xFF0000;
    //SDL_FillRect(psurface,&rect,color);
    //draw_at_coordinate(psurface,&rect,color);
    draw_grid(psurface);
    int y;
    SDL_Rect rectf;
    rectf.w = 2;
    rectf.h = 2;
    Uint32 color = 0xFFFFFF;
    for (int x = -width/2; x < width/2 ; x++)
    {
        double scaled_x = (double)x / X_SCALE_FACTOR;
        y = (int)(evaluate_y_value(expression,scaled_x) * Y_SCALE_FACTOR);
        rectf.x = x;
        rectf.y = y;
        draw_at_coordinate(psurface,&rectf,color);
    }
    
    SDL_Event event;
    int app_running = 1;
    while (app_running) {

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                app_running = 0;
            }
        }
        SDL_UpdateWindowSurface(pwindow);
        // 4. Give time to OS (VERY IMPORTANT)
        SDL_Delay(10);
    }

    // 5. Cleanup
    SDL_DestroyWindow(pwindow);
    SDL_Quit();
    te_free(expression);

    return 0;
}
