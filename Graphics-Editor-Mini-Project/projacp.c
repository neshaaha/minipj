#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_SHAPES 100

#define PIXEL_DRAWN '*'
#define PIXEL_EMPTY '_'

/* Structure to store object parameters */
typedef struct {
    int id;         /* Unique identification number */
    int type;       /* 1 = Straight Line, 2 = Rectangle, 3 = Circle, 4 = Triangle */
    int x1, y1;     /* Coordinates for point 1 / top-left corner / center */
    int x2, y2;     /* Coordinates for point 2 / width and height / radius */
    int x3, y3;     /* Coordinates for point 3 (only used for Triangles) */
} Shape;

/* Global drawing area and object registry */
char canvas[HEIGHT][WIDTH];
Shape shapes[MAX_SHAPES];
int shapeCount = 0;
int nextId = 1;

/* Clears input buffer to prevent infinite loops on invalid characters */
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* Validates and reads an integer input within a specified range */
int getIntegerInput(const char *prompt, int min_val, int max_val) {
    int value;
    char term;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d%c", &value, &term) == 2 && (term == '\n' || term == ' ')) {
            if (value >= min_val && value <= max_val) {
                return value;
            } else {
                printf("\033[1;31mError: Input must be between %d and %d.\033[0m\n", min_val, max_val);
            }
        } else {
            printf("\033[1;31mError: Invalid input. Please enter an integer.\033[0m\n");
            clearInputBuffer();
        }
    }
}

/* Clears the canvas buffer by setting all cells to empty */
void clearCanvas() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = PIXEL_EMPTY;
        }
    }
}

/* Sets a pixel in the canvas with boundary checks */
void drawPixel(int x, int y) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = PIXEL_DRAWN;
    }
}

/* Bresenham's Line Algorithm */
void drawLine(int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;

    while (1) {
        drawPixel(x1, y1);
        if (x1 == x2 && y1 == y2) {
            break;
        }
        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x1 += sx;
        }
        if (e2 < dx) {
            err += dx;
            y1 += sy;
        }
    }
}

/* Rectangle drawing (draws outline borders) */
void drawRectangle(int x, int y, int w, int h) {
    if (w <= 0 || h <= 0) return;
    
    // Draw top and bottom borders
    for (int cx = x; cx < x + w; cx++) {
        drawPixel(cx, y);
        drawPixel(cx, y + h - 1);
    }
    // Draw left and right borders
    for (int cy = y; cy < y + h; cy++) {
        drawPixel(x, cy);
        drawPixel(x + w - 1, cy);
    }
}

/* Midpoint Circle Drawing Algorithm */
void drawCircle(int cx, int cy, int r) {
    if (r < 0) return;
    
    int x = 0;
    int y = r;
    int d = 3 - 2 * r;

    drawPixel(cx + x, cy + y);
    drawPixel(cx - x, cy + y);
    drawPixel(cx + x, cy - y);
    drawPixel(cx - x, cy - y);
    drawPixel(cx + y, cy + x);
    drawPixel(cx - y, cy + x);
    drawPixel(cx + y, cy - x);
    drawPixel(cx - y, cy - x);

    while (y >= x) {
        x++;
        if (d > 0) {
            y--;
            d = d + 4 * (x - y) + 10;
        } else {
            d = d + 4 * x + 6;
        }
        drawPixel(cx + x, cy + y);
        drawPixel(cx - x, cy + y);
        drawPixel(cx + x, cy - y);
        drawPixel(cx - x, cy - y);
        drawPixel(cx + y, cy + x);
        drawPixel(cx - y, cy + x);
        drawPixel(cx + y, cy - x);
        drawPixel(cx - y, cy - x);
    }
}

/* Triangle drawing (connects the three coordinates using lines) */
void drawTriangle(int x1, int y1, int x2, int y2, int x3, int y3) {
    drawLine(x1, y1, x2, y2);
    drawLine(x2, y2, x3, y3);
    drawLine(x3, y3, x1, y1);
}

/* Clears canvas and re-draws all active objects from shapes array */
void renderCanvas() {
    clearCanvas();
    for (int i = 0; i < shapeCount; i++) {
        Shape *s = &shapes[i];
        if (s->type == 1) {
            drawLine(s->x1, s->y1, s->x2, s->y2);
        } else if (s->type == 2) {
            drawRectangle(s->x1, s->y1, s->x2, s->y2);
        } else if (s->type == 3) {
            drawCircle(s->x1, s->y1, s->x2);
        } else if (s->type == 4) {
            drawTriangle(s->x1, s->y1, s->x2, s->y2, s->x3, s->y3);
        }
    }
}

/* Renders coordinates and borders to display the 80x25 canvas */
void displayCanvas() {
    printf("\n");
    // Print column coordinate headers (tens place)
    printf("     ");
    for (int x = 0; x < WIDTH; x++) {
        if (x % 10 == 0) {
            printf("%d", (x / 10) % 10);
        } else {
            printf(" ");
        }
    }
    printf("\n");
    
    // Print column coordinate headers (ones place)
    printf("     ");
    for (int x = 0; x < WIDTH; x++) {
        printf("%d", x % 10);
    }
    printf("\n");

    // Top boundary
    printf("    +");
    for (int x = 0; x < WIDTH; x++) {
        printf("-");
    }
    printf("+\n");

    // Print grid contents with row indices
    for (int y = 0; y < HEIGHT; y++) {
        printf("%2d  |", y);
        for (int x = 0; x < WIDTH; x++) {
            putchar(canvas[y][x]);
        }
        printf("|\n");
    }

    // Bottom boundary
    printf("    +");
    for (int x = 0; x < WIDTH; x++) {
        printf("-");
    }
    printf("+\n\n");
}

/* Lists all created shapes currently stored in the array */
void displayShapesList() {
    printf("\n=================== ACTIVE SHAPES ===================\n");
    if (shapeCount == 0) {
        printf("No shapes created yet.\n");
    } else {
        printf("%-5s %-12s %-40s\n", "ID", "Type", "Parameters");
        printf("-----------------------------------------------------\n");
        for (int i = 0; i < shapeCount; i++) {
            Shape *s = &shapes[i];
            char typeStr[15];
            char paramStr[100];
            if (s->type == 1) {
                sprintf(typeStr, "Line");
                sprintf(paramStr, "Start: (%d, %d), End: (%d, %d)", s->x1, s->y1, s->x2, s->y2);
            } else if (s->type == 2) {
                sprintf(typeStr, "Rectangle");
                sprintf(paramStr, "Top-Left: (%d, %d), Width: %d, Height: %d", s->x1, s->y1, s->x2, s->y2);
            } else if (s->type == 3) {
                sprintf(typeStr, "Circle");
                sprintf(paramStr, "Center: (%d, %d), Radius: %d", s->x1, s->y1, s->x2);
            } else if (s->type == 4) {
                sprintf(typeStr, "Triangle");
                sprintf(paramStr, "P1: (%d, %d), P2: (%d, %d), P3: (%d, %d)", s->x1, s->y1, s->x2, s->y2, s->x3, s->y3);
            }
            printf("%-5d %-12s %-40s\n", s->id, typeStr, paramStr);
        }
    }
    printf("=====================================================\n\n");
}

/* Inserts a new shape registry and redrafts canvas */
void addShape() {
    if (shapeCount >= MAX_SHAPES) {
        printf("\033[1;31mError: Maximum object limit reached (%d).\033[0m\n", MAX_SHAPES);
        return;
    }

    printf("\n--- INSERT NEW SHAPE ---\n");
    printf("1. Straight Line\n");
    printf("2. Rectangle\n");
    printf("3. Circle\n");
    printf("4. Triangle\n");
    int choice = getIntegerInput("Select shape type (1-4): ", 1, 4);

    Shape newShape;
    newShape.id = nextId++;
    newShape.type = choice;

    if (choice == 1) {
        printf("\nDrawing a Straight Line:\n");
        newShape.x1 = getIntegerInput("Enter start X (0-79): ", 0, WIDTH - 1);
        newShape.y1 = getIntegerInput("Enter start Y (0-24): ", 0, HEIGHT - 1);
        newShape.x2 = getIntegerInput("Enter end X (0-79):   ", 0, WIDTH - 1);
        newShape.y2 = getIntegerInput("Enter end Y (0-24):   ", 0, HEIGHT - 1);
    } else if (choice == 2) {
        printf("\nDrawing a Rectangle:\n");
        newShape.x1 = getIntegerInput("Enter top-left X (0-79): ", 0, WIDTH - 1);
        newShape.y1 = getIntegerInput("Enter top-left Y (0-24): ", 0, HEIGHT - 1);
        newShape.x2 = getIntegerInput("Enter width (1-80):      ", 1, WIDTH);
        newShape.y2 = getIntegerInput("Enter height (1-25):     ", 1, HEIGHT);
    } else if (choice == 3) {
        printf("\nDrawing a Circle:\n");
        newShape.x1 = getIntegerInput("Enter center X (0-79): ", 0, WIDTH - 1);
        newShape.y1 = getIntegerInput("Enter center Y (0-24): ", 0, HEIGHT - 1);
        newShape.x2 = getIntegerInput("Enter radius (1-40):   ", 1, 40);
    } else if (choice == 4) {
        printf("\nDrawing a Triangle:\n");
        newShape.x1 = getIntegerInput("Enter P1 X (0-79): ", 0, WIDTH - 1);
        newShape.y1 = getIntegerInput("Enter P1 Y (0-24): ", 0, HEIGHT - 1);
        newShape.x2 = getIntegerInput("Enter P2 X (0-79): ", 0, WIDTH - 1);
        newShape.y2 = getIntegerInput("Enter P2 Y (0-24): ", 0, HEIGHT - 1);
        newShape.x3 = getIntegerInput("Enter P3 X (0-79): ", 0, WIDTH - 1);
        newShape.y3 = getIntegerInput("Enter P3 Y (0-24): ", 0, HEIGHT - 1);
    }

    /* Save to array and re-draw */
    shapes[shapeCount++] = newShape;
    renderCanvas();
    printf("\n\033[1;32mShape added successfully! (ID: %d)\033[0m\n", newShape.id);
}

/* Removes a shape from list by ID and updates canvas */
void deleteShape() {
    if (shapeCount == 0) {
        printf("\033[1;31mError: No shapes exist to delete.\033[0m\n");
        return;
    }

    displayShapesList();
    int id = getIntegerInput("Enter the ID of the shape to delete: ", 1, 99999);

    int foundIdx = -1;
    for (int i = 0; i < shapeCount; i++) {
        if (shapes[i].id == id) {
            foundIdx = i;
            break;
        }
    }

    if (foundIdx == -1) {
        printf("\033[1;31mError: Shape ID %d not found.\033[0m\n", id);
        return;
    }

    // Shift elements left to overwrite deleted index
    for (int i = foundIdx; i < shapeCount - 1; i++) {
        shapes[i] = shapes[i + 1];
    }
    shapeCount--;
    
    renderCanvas();
    printf("\n\033[1;32mShape %d deleted successfully!\033[0m\n", id);
}

/* Modifies parameter specifications of a shape by ID */
void modifyShape() {
    if (shapeCount == 0) {
        printf("\033[1;31mError: No shapes exist to modify.\033[0m\n");
        return;
    }

    displayShapesList();
    int id = getIntegerInput("Enter the ID of the shape to modify: ", 1, 99999);

    int foundIdx = -1;
    for (int i = 0; i < shapeCount; i++) {
        if (shapes[i].id == id) {
            foundIdx = i;
            break;
        }
    }

    if (foundIdx == -1) {
        printf("\033[1;31mError: Shape ID %d not found.\033[0m\n", id);
        return;
    }

    Shape *s = &shapes[foundIdx];
    printf("\n--- MODIFYING SHAPE (ID: %d) ---\n", s->id);

    if (s->type == 1) {
        printf("Current parameters -> Start: (%d, %d), End: (%d, %d)\n", s->x1, s->y1, s->x2, s->y2);
        s->x1 = getIntegerInput("Enter new start X (0-79): ", 0, WIDTH - 1);
        s->y1 = getIntegerInput("Enter new start Y (0-24): ", 0, HEIGHT - 1);
        s->x2 = getIntegerInput("Enter new end X (0-79):   ", 0, WIDTH - 1);
        s->y2 = getIntegerInput("Enter new end Y (0-24):   ", 0, HEIGHT - 1);
    } else if (s->type == 2) {
        printf("Current parameters -> Top-Left: (%d, %d), Width: %d, Height: %d\n", s->x1, s->y1, s->x2, s->y2);
        s->x1 = getIntegerInput("Enter new top-left X (0-79): ", 0, WIDTH - 1);
        s->y1 = getIntegerInput("Enter new top-left Y (0-24): ", 0, HEIGHT - 1);
        s->x2 = getIntegerInput("Enter new width (1-80):      ", 1, WIDTH);
        s->y2 = getIntegerInput("Enter new height (1-25):     ", 1, HEIGHT);
    } else if (s->type == 3) {
        printf("Current parameters -> Center: (%d, %d), Radius: %d\n", s->x1, s->y1, s->x2);
        s->x1 = getIntegerInput("Enter new center X (0-79): ", 0, WIDTH - 1);
        s->y1 = getIntegerInput("Enter new center Y (0-24): ", 0, HEIGHT - 1);
        s->x2 = getIntegerInput("Enter new radius (1-40):   ", 1, 40);
    } else if (s->type == 4) {
        printf("Current parameters -> P1: (%d, %d), P2: (%d, %d), P3: (%d, %d)\n", s->x1, s->y1, s->x2, s->y2, s->x3, s->y3);
        s->x1 = getIntegerInput("Enter new P1 X (0-79): ", 0, WIDTH - 1);
        s->y1 = getIntegerInput("Enter new P1 Y (0-24): ", 0, HEIGHT - 1);
        s->x2 = getIntegerInput("Enter new P2 X (0-79): ", 0, WIDTH - 1);
        s->y2 = getIntegerInput("Enter new P2 Y (0-24): ", 0, HEIGHT - 1);
        s->x3 = getIntegerInput("Enter new P3 X (0-79): ", 0, WIDTH - 1);
        s->y3 = getIntegerInput("Enter new P3 Y (0-24): ", 0, HEIGHT - 1);
    }

    renderCanvas();
    printf("\n\033[1;32mShape %d modified successfully!\033[0m\n", id);
}

int main() {
    /* Initialize blank canvas */
    clearCanvas();

    while (1) {
        printf("\n=================== 2D GRAPHICS EDITOR ===================\n");
        printf("1. Insert New Shape (Line, Rect, Circle, Triangle)\n");
        printf("2. Remove Existing Shape\n");
        printf("3. Edit / Reposition Shape\n");
        printf("4. Display List of Active Shapes\n");
        printf("5. Refresh & Display Canvas Drawing\n");
        printf("6. Exit Program\n");
        printf("==========================================================\n");
        
        int choice = getIntegerInput("Enter your choice (1-6): ", 1, 6);

        switch (choice) {
            case 1:
                addShape();
                displayCanvas();
                break;
            case 2:
                deleteShape();
                displayCanvas();
                break;
            case 3:
                modifyShape();
                displayCanvas();
                break;
            case 4:
                displayShapesList();
                break;
            case 5:
                renderCanvas();
                displayCanvas();
                break;
            case 6:
                printf("\nExiting editor. Thank you!\n");
                return 0;
        }
    }
    return 0;
}