#include "Collision_Detection.h";




    void collisionDetection(std::vector<Body>&bodies, std::vector<Body>&meteors) {
        int Boundary = 10000;

        for (int j = meteors.size() - 1; j >= 0; j--) {
            bool collided = false;

            // Check if out of bounds
            if (std::abs(meteors[j].pos_x) > Boundary ||
                std::abs(meteors[j].pos_y) > Boundary ||
                std::abs(meteors[j].pos_z) > Boundary) {
                meteors.erase(meteors.begin() + j);
                continue;
            }
           
            // Check collision with every body
            for (int i = 0; i < bodies.size(); i++) {
                float dx = meteors[j].pos_x - bodies[i].pos_x;
                float dy = meteors[j].pos_y - bodies[i].pos_y;
                float dz = meteors[j].pos_z - bodies[i].pos_z;
                float distance = sqrt(dx * dx + dy * dy + dz * dz);

                if (distance <= meteors[j].r + bodies[i].r || distance < 0.0f) {
                    collided = true;
                    break;
                }
                float radiusSum = meteors[j].r + bodies[i].r;
                if (distance <= radiusSum) {
                    meteors.erase(meteors.begin() + j);
                    break; // already deleted, move to next meteor
                }
            }

            if (collided) {
                meteors.erase(meteors.begin() + j);
            }
        }
    }
