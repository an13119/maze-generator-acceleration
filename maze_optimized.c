                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdint.h>

#define PROGRAM_NAME "maze"

typedef struct node
{
    size_t x, y;
} node_t;

int main(int argc, char *argv[])
{
    int status = EXIT_SUCCESS;

    FILE *output_fd = NULL;

    uint8_t *maze = NULL;
    int *visited = NULL;
    node_t *stack = NULL;

    srand(0); // NOLINT(cert-msc51-cpp), we want a predictable sequence

    if (argc != 4) {
        fprintf(
            stderr,
            "Usage:\n"
            "\t%s <maze width up to 16384> <maze height up to 16384> <path to the output `.pbm` file>\n",
            PROGRAM_NAME
        );

        status = EXIT_FAILURE;
        goto end;
    }

    long size = strtol(argv[1], NULL, 10);
    if (size < 0) {
        fputs("Maze width should not be a negative number\n", stderr);

        status = EXIT_FAILURE;
        goto end;
    }
    size_t maze_width = (size_t) size;
    size_t maze_width_with_walls = 1 + maze_width * 2;

    size = strtol(argv[2], NULL, 10);
    if (size < 0) {
        fputs("Maze height should not be a negative number\n", stderr);

        status = EXIT_FAILURE;
        goto end;
    }
    size_t maze_height = (size_t) size;
    size_t maze_height_with_walls = 1 + maze_height * 2;

    const char *output_file = (const char *) argv[3];
    output_fd = fopen(output_file, "w");
    if (!output_fd) {
        perror("Failed to open the output `.pbm` file for writing");

        status = EXIT_FAILURE;
        goto end;
    }

    if (fprintf(output_fd, "P1\n%ld %ld\n", maze_width_with_walls, maze_height_with_walls) < 0) {
        perror("Failed to write the PBM header with the type and size information to the output `.pbm` file");

        status = EXIT_FAILURE;
        goto end;
    }

    size_t maze_size = maze_width_with_walls * maze_height_with_walls;
    maze = malloc(maze_size * sizeof(*maze));
    if (!maze) {
        perror("Failed to allocate memory to store columns of the maze");

        status = EXIT_FAILURE;
        goto end;
    }
    for (size_t i = 0; i < maze_size; ++i) {
         maze[i] = 1;
    }

    size_t visited_path_size = maze_width * maze_height;
    visited = calloc(visited_path_size, sizeof(*visited));
    if (!visited) {
        perror("Failed to allocate memory to store columns of the visited cell flags");

        status = EXIT_FAILURE;
        goto end;
    }

    long neighbour_dx[] = {  0, 1, 0, -1 };
    long neighbour_dy[] = { -1, 0, 1,  0 };
    long curr_x = 0, curr_y = 0;

    stack = malloc(visited_path_size * sizeof(*stack));
    size_t stack_top = 0;
    if (!stack) {
        perror("Failed to allocate memory to store the backtracking stack");

        status = EXIT_FAILURE;
        goto end;
    }

    stack[stack_top].x = 0;
    stack[stack_top].y = 0;
    stack_top++;
    visited[0] = 1;
    maze[1 * maze_width_with_walls + 1] = 0;

    while (stack_top > 0) {
        stack_top--;
        node_t popped = stack[stack_top];

        long unvisited_dx[4]; long unvisited_dy[4];
        size_t unvisited = 0;
        for (size_t i = 0; i < 4; ++i) {
            curr_x = (long) popped.x + neighbour_dx[i];
            curr_y = (long) popped.y + neighbour_dy[i];
            if (curr_x >= 0 && curr_x < (long) maze_width  &&
                curr_y >= 0 && curr_y < (long) maze_height &&
                    !visited[curr_y * maze_width + curr_x]) {
                unvisited_dx[unvisited] = neighbour_dx[i];
                unvisited_dy[unvisited] = neighbour_dy[i];
                ++unvisited;
            }
        }

        if (unvisited > 0) {
            stack[stack_top].x = popped.x;
            stack[stack_top].y = popped.y;
            stack_top++;

            size_t i = rand() % unvisited; // NOLINT(cert-msc50-cpp)
            curr_x = (long) popped.x + unvisited_dx[i];
            curr_y = (long) popped.y + unvisited_dy[i];

            stack[stack_top].x = curr_x;
            stack[stack_top].y = curr_y;
            stack_top++;

            visited[curr_y * maze_width + curr_x] = 1;
            maze[(1 + curr_y * 2) * maze_width_with_walls + (1 + curr_x * 2)] = 0;

            size_t wall_x = (1 + popped.x * 2) + unvisited_dx[i];
            size_t wall_y = (1 + popped.y * 2) + unvisited_dy[i];
            maze[wall_y * maze_width_with_walls + wall_x] = 0;
        } 
    }

    for (size_t y = 0; y < maze_height_with_walls; ++y) {
        for (size_t x = 0; x < maze_width_with_walls; ++x) {
            fprintf(output_fd, "%d ", (int) maze[y * maze_width_with_walls + x]);
        }
        fputs("\n", output_fd);
    }

end:
    free(stack);
    free(visited);
    free(maze);

    if (output_fd) {
        fclose(output_fd);
        output_fd = NULL;
    }

    return status;
}


