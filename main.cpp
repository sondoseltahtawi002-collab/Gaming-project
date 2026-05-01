#include <allegro.h>
const int SCREEN_w = 800;
const int SCREEN_h = 600;
struct Player {
 int x, y;
 int w, h;
 int speed;
};
bool checkCollision(Player a, Player b) {
 return (a.x < b.x + b.w &&
 a.x + a.w > b.x &&
 a.y < b.y + b.h &&
 a.y + a.h > b.y);
}
void keepInsideScreen(Player &p) {
 if (p.x < 0) p.x = 0;
 if (p.y < 0) p.y = 0;
 if (p.x + p.w > SCREEN_w) p.x = SCREEN_w - p.w;
 if (p.y + p.h > SCREEN_h) p.y = SCREEN_h - p.h;
}
int main() {
 allegro_init();
 install_keyboard();
 set_color_depth(32);
 set_gfx_mode(GFX_AUTODETECT_WINDOWED, SCREEN_w, SCREEN_h, 0, 0);
 BITMAP* buffer = create_bitmap(SCREEN_w, SCREEN_h);
 Player p1 = {100, 250, 50, 50, 5};
 Player p2 = {600, 250, 50, 50, 5};
 while (!key[KEY_ESC]) {
 Player old_p1 = p1;
 Player old_p2 = p2;
 if (key[KEY_W]) p1.y -= p1.speed;
 if (key[KEY_S]) p1.y += p1.speed;
 if (key[KEY_A]) p1.x -= p1.speed;
 if (key[KEY_D]) p1.x += p1.speed;
 if (key[KEY_I]) p2.y -= p2.speed;
 if (key[KEY_K]) p2.y += p2.speed;
 if (key[KEY_J]) p2.x -= p2.speed;
 if (key[KEY_L]) p2.x += p2.speed;
 keepInsideScreen(p1);
 keepInsideScreen(p2);
 if (checkCollision(p1, p2)) {
 p1 = old_p1;
 p2 = old_p2;
 }
 clear_to_color(buffer, makecol(0, 0, 0));
 rectfill(buffer, p1.x, p1.y, p1.x + p1.w, p1.y + p1.h, makecol(0, 255, 0));
 rectfill(buffer, p2.x, p2.y, p2.x + p2.w, p2.y + p2.h, makecol(255, 0, 0));
 blit(buffer, screen, 0, 0, 0, 0, SCREEN_w, SCREEN_h);
 rest(16);
 }
 destroy_bitmap(buffer);
 return 0;
}
END_OF_MAIN();
