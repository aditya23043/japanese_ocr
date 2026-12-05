#include <stdio.h>
#include <MiniFB.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

/* I do not exactly remember the algorithm I used to implement it 
 * but this will be close to how an english ocr works
 *
 * then why do we need this? doesnt this already exist?
 * lets check it out
 *
 * to answer the question, ill list reasons as points
 * - need it to work along with my japanese learning program
 *   so need a custom interface for it instead of just inputting an image to a website
 * - need it to be fast; real time
 * - would like to input the image by hand drawing using either my ipad or my pen tablet
 * etc
 *
 * so let us get started
 *
 * wait 
 * i havent discussed the algo 
 * let us remember it 
 *
 * lda: linear discriminant analysis is the simplest thing i remember which might be relevant here
 * yeah, it was about figuring out the features that actually "mattered" i.e. with the highest
 * variance
 *
 * i remember solving the 28x28 handdrawn to digits problem
 * in that case, we were given the dataset
 * heere, i would like to make that myself
 * each pixel is a feature i think
 *
 * firstly we need to figure out the "interface" to draw our characters.
 */

#define WIDTH 800
#define HEIGHT 600

#define RADIUS 5

#define BOUNDS_CHECK(x, y) x < WIDTH && y < HEIGHT && x >= 0 && y >= 0

void handle_key(struct mfb_window *win, mfb_key key, mfb_key_mod mod, bool is_pressed);
void handle_mouse_move(struct mfb_window *win, int x, int y);
void handle_mouse_click(struct mfb_window *win, mfb_mouse_button button, mfb_key_mod mod, bool is_pressed);

uint32_t *buf = NULL;
int left_down = 0;

int main(void)
{
    struct mfb_window *win = mfb_open_ex("japanese ocr", WIDTH, HEIGHT, MFB_WF_BORDERLESS);
    if(!win) return 1;

    mfb_set_keyboard_callback(win, handle_key);
    mfb_set_mouse_move_callback(win, handle_mouse_move);
    mfb_set_mouse_button_callback(win, handle_mouse_click);

    buf = malloc(800*600*4);

    mfb_update_state state;

    char title[64] = {0};
    snprintf(title, sizeof(title), "%d", mfb_get_target_fps());
    mfb_set_title(win, title);

    do
    {
        state = mfb_update_ex(win, buf, 800, 600);
        if(state != MFB_STATE_OK) break;
    } while (mfb_wait_sync(win));

    free(buf);

    return 0;
}

void handle_key(struct mfb_window *win, mfb_key key, mfb_key_mod mod, bool is_pressed)
{
    if(key == MFB_KB_KEY_Q)
    {
        mfb_close(win);
    }
}

void handle_mouse_move(struct mfb_window *win, int x, int y)
{
    if(left_down)
    {
        for(int i = x-RADIUS; i <= x+RADIUS; i++)
        {
            for(int j = y-RADIUS; j <= y+RADIUS; j++)
            {
                if(BOUNDS_CHECK(i, j))
                    buf[i + (j * WIDTH)] = 0xcd0245;
            }
        }
    }
}

void handle_mouse_click(struct mfb_window *win, mfb_mouse_button button, mfb_key_mod mod, bool is_pressed)
{
    if(button == MFB_MOUSE_LEFT && is_pressed) left_down = 1; 
    else left_down = 0;
}

void draw_line(int x0, int y0, int x1, int y1)
{
    int N = 8;
    int M = 15;

    int I = 0xcd0245;

    int k = (y1-y0)/(x1-x0);
    float d = floor((k << M) + 0.5);
}
