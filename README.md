![cub3d.png](cub3d.png)

# Cub3D

This project is a 3D game built using the raycasting technique, similar to the classic game Wolfenstein 3D. It is written in C and uses the MiniLibX library for graphics rendering. The project is divided into two parts: a mandatory part with the core features, and a bonus part with additional enhancements.

## Core Concepts: Raycasting

The heart of this project is the raycasting engine. Raycasting is a rendering technique to create a 3D perspective from a 2D map. Here's how it works in this project:

1.  **The World is a 2D Grid:** The game world is represented by a 2D array (the map), where different characters represent walls, open spaces, and the player's starting position.

2.  **Casting Rays:** For every vertical column of the screen, a ray is cast from the player's position into the 2D map. The angle of the ray is determined by the player's viewing direction and the current screen column.

3.  **DDA Algorithm:** The project uses the Digital Differential Analysis (DDA) algorithm to efficiently determine where the ray intersects with a wall in the 2D grid. The DDA algorithm "walks" along the ray's path, checking each grid cell until a wall is found.

4.  **Calculating Distance:** Once a wall is hit, the distance from the player to the wall is calculated. To prevent a "fisheye" effect, the perpendicular distance is used.

5.  **Rendering the Walls:** The height of the wall slice to be drawn on the screen is inversely proportional to the calculated distance. A shorter distance results in a taller wall slice, creating the illusion of depth.

6.  **Texture Mapping:** Each wall slice is textured based on which side of the wall was hit (north, south, east, or west). The correct column of the texture is drawn onto the vertical screen slice.

## Implementation Details

### Parsing

The `.cub` file, which defines the map and textures, is parsed as follows:

1.  **File Reading:** The entire file is read into memory.
2.  **Data Extraction:** The first six lines of the file are parsed to extract the paths to the north, south, east, and west wall textures, as well as the floor and ceiling colors.
3.  **Map Parsing:** The remainder of the file is parsed as the game map. The map is validated to ensure it is enclosed by walls.
4.  **Player Initialization:** The player's starting position and orientation are determined from the map, and the corresponding 'N', 'S', 'E', or 'W' character is replaced with '0' (open space).

### Rendering

-   The rendering is done using the MiniLibX library.
-   A new image is created for each frame.
-   The floor and ceiling are drawn as solid colors.
-   The raycasting algorithm is executed for each screen column to render the walls.
-   The final image is pushed to the window.

### Controls (Mandatory)

-   **W, A, S, D:** Move forward, left, backward, and right.
-   **Left/Right Arrow Keys:** Rotate the player's view.
-   **ESC:** Exit the game.

The input is handled using a boolean flag system for smooth, continuous movement. When a key is pressed, a flag is set, and when it's released, the flag is cleared. The game loop checks these flags on each frame to update the player's position and angle.

## Bonus Features

The bonus version of the project includes several enhancements:

-   **Minimap:** A circular minimap is displayed on the screen, showing the player's position, the surrounding walls, and the player's field of view.
-   **Doors:** The map can contain doors ('D'). These doors will open automatically when the player is near and close when the player moves away.
-   **Mouse Control:** The player's view can be controlled with the mouse for a more modern and fluid gameplay experience.

## How to Run

### Prerequisites

-   A C compiler (like `gcc` or `clang`)
-   The `make` utility
-   MiniLibX and its dependencies (`X11`, `Xext`)

### Compilation

1.  **Clone the repository:**
    ```bash
    git clone https://github.com/aliibrn/cub.3d.git
    cd cub.3d
    ```

2.  **Compile the mandatory part:**
    ```bash
    make
    ```

3.  **Compile the bonus part:**
    ```bash
    make bonus
    ```

### Execution

-   **Run the mandatory version:**
    ```bash
    ./cub3D maps/mandatory.cub
    ```

-   **Run the bonus version:**
    ```bash
    ./cub3D_bonus maps/bonus.cub
    ```

You can replace `maps/mandatory.cub` and `maps/bonus.cub` with any valid `.cub` map file.
