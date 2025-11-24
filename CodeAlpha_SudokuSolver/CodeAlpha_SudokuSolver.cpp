#include <windows.h>
#include <string>
#include <vector>

// --- GLOBAL VARIABLES ---
// This 2D array represents the Sudoku Grid (9 rows, 9 columns).
// '0' indicates an empty cell that needs to be solved.
int grid[9][9] = {
    { 5, 3, 0, 0, 7, 0, 0, 0, 0 },
    { 6, 0, 0, 1, 9, 5, 0, 0, 0 },
    { 0, 9, 8, 0, 0, 0, 0, 6, 0 },
    { 8, 0, 0, 0, 6, 0, 0, 0, 3 },
    { 4, 0, 0, 8, 0, 3, 0, 0, 1 },
    { 7, 0, 0, 0, 2, 0, 0, 0, 6 },
    { 0, 6, 0, 0, 0, 0, 2, 8, 0 },
    { 0, 0, 0, 4, 1, 9, 0, 0, 5 },
    { 0, 0, 0, 0, 8, 0, 0, 7, 9 }
};

// --- FUNCTION 1: CHECK RULES (Safety Check) ---
// This function checks if it is safe to place a number 'num' at 'row, col'.
// It checks 3 rules: Row, Column, and the 3x3 Subgrid.
bool isSafe(int row, int col, int num) {

    // Rule 1 & 2: Check the entire Row and Column
    for (int x = 0; x < 9; x++)
        if (grid[row][x] == num || grid[x][col] == num) return false; // Number already exists!

    // Rule 3: Check the 3x3 Subgrid
    // Calculate the top-left corner of the 3x3 box
    int startRow = row - row % 3, startCol = col - col % 3;

    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (grid[i + startRow][j + startCol] == num) return false; // Number exists in the box!

    return true; // It is safe to place the number
}

// --- FUNCTION 2: SOLVER (Backtracking Algorithm) ---
// This recursive function tries to fill the grid number by number.
bool solveSudoku(int row, int col) {

    // Base Case: If we reached row 8 and col 9, the puzzle is fully solved!
    if (row == 8 && col == 9) return true;

    // If column ends (col 9), move to the next row (row + 1) and reset col to 0
    if (col == 9) { row++; col = 0; }

    // If the current cell is not empty (not 0), skip to the next cell
    if (grid[row][col] != 0) return solveSudoku(row, col + 1);

    // Try numbers from 1 to 9 in the empty cell
    for (int num = 1; num <= 9; num++) {

        // Check if the number follows Sudoku rules
        if (isSafe(row, col, num)) {
            grid[row][col] = num; // Place the number tentatively

            // Recursion: Try to solve the rest of the grid
            if (solveSudoku(row, col + 1)) return true;
        }

        // Backtracking: If the number didn't lead to a solution, reset cell to 0
        // and try the next number in the loop
        grid[row][col] = 0;
    }
    return false; // Trigger backtracking
}

// --- FUNCTION 3: DRAWING (GUI Visuals) ---
// This function draws the lines and numbers on the window.
void DrawGrid(HDC hdc) {
    int cellSize = 40; // Size of each box in pixels
    int startX = 20;   // X position to start drawing
    int startY = 20;   // Y position to start drawing

    // Create Pens for drawing lines (Thick for borders, Thin for cells)
    HPEN hPenThick = CreatePen(PS_SOLID, 3, RGB(0, 0, 0));
    HPEN hPenThin = CreatePen(PS_SOLID, 1, RGB(100, 100, 100));

    // Loop to draw the grid lines (Horizontal and Vertical)
    for (int i = 0; i <= 9; i++) {
        if (i % 3 == 0) SelectObject(hdc, hPenThick); // Use thick pen for every 3rd line
        else SelectObject(hdc, hPenThin);

        // Draw Horizontal Line
        MoveToEx(hdc, startX, startY + (i * cellSize), NULL);
        LineTo(hdc, startX + (9 * cellSize), startY + (i * cellSize));

        // Draw Vertical Line
        MoveToEx(hdc, startX + (i * cellSize), startY, NULL);
        LineTo(hdc, startX + (i * cellSize), startY + (9 * cellSize));
    }

    // Create Font for the Numbers
    HFONT hFont = CreateFont(30, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Arial");
    SelectObject(hdc, hFont);

    // Loop to draw the Numbers inside the cells
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (grid[i][j] != 0) {
                // Convert number to text
                std::wstring s = std::to_wstring(grid[i][j]);

                // Calculate the rectangle area for the text
                RECT rect = { startX + (j * cellSize), startY + (i * cellSize), startX + ((j + 1) * cellSize), startY + ((i + 1) * cellSize) };

                // Draw the text in the center of the rectangle
                DrawText(hdc, s.c_str(), -1, &rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            }
        }
    }
    // Cleanup: Delete pens and fonts to free memory
    DeleteObject(hPenThick);
    DeleteObject(hPenThin);
    DeleteObject(hFont);
}

// --- FUNCTION 4: WINDOW PROCEDURE (Event Handler) ---
// This handles button clicks, painting, and closing.
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_CREATE:
        // Create the "SOLVE" button when window starts
        CreateWindow(L"BUTTON", L"SOLVE", WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
            400, 50, 100, 40, hWnd, (HMENU)1, ((LPCREATESTRUCT)lParam)->hInstance, NULL);
        break;

    case WM_COMMAND:
        // Check if "SOLVE" button (ID 1) was clicked
        if (LOWORD(wParam) == 1) {
            solveSudoku(0, 0); // Run the solver algorithm
            InvalidateRect(hWnd, NULL, TRUE); // Refresh the window to show the solution
        }
        break;

    case WM_PAINT:
    {
        // Handle painting (drawing the grid)
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        DrawGrid(hdc); // Call our custom draw function
        EndPaint(hWnd, &ps);
    }
    break;

    case WM_DESTROY:
        // Close the application when the X button is clicked
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

// --- FUNCTION 5: MAIN ENTRY POINT ---
// This is where the Windows Application starts.
int APIENTRY wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPWSTR lpCmdLine, int nCmdShow) {
    // Define the Window Class (Settings like background color, cursor, etc.)
    WNDCLASSEXW wcex = { sizeof(WNDCLASSEX), CS_HREDRAW | CS_VREDRAW, WndProc, 0, 0, hInstance, NULL, LoadCursor(NULL, IDC_ARROW), (HBRUSH)(COLOR_WINDOW + 1), NULL, L"SudokuClass", NULL };
    RegisterClassExW(&wcex);

    // Create the Window
    HWND hWnd = CreateWindowW(L"SudokuClass", L"Sudoku Solver GUI", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, 0, 600, 450, NULL, NULL, hInstance, NULL);

    if (!hWnd) return FALSE;

    // Show and Update the Window
    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    // Message Loop: Keeps the application running and listening for events
    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return (int)msg.wParam;
}