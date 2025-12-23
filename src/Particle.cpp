#include <math.h>
#include <vector>
#include <iostream>

// Define the Particle class to represent a particle in the simulation
class Particle
{
public:
    // Position vector (x, y, z)
    std::vector<double> pos;

    // Velocity vector (x, y, z)
    std::vector<double> velo;
    // Modification to velocity due to collisions
    std::vector<double> coll_velo_mod;

    // Constant properties: mass, radius, name, and charge
    double const MASS;
    double const RADIUS;
    std::string const NAME;
    double const charge; // treating as const, no charge induction and no change in charge such as

    // Acceleration vector (x, y, z)
    std::vector<double> accel;

    // Constructor: initialize particle from a vector of strings containing attributes
    Particle(std::vector<std::string> c)
        : pos(3), accel(3), velo(3), coll_velo_mod(3, 0), NAME(c[0]), MASS(stod(c[7])), RADIUS(stod(c[8])), charge(stod(c[9]))
    {
        for (unsigned int i = 1; i < 4; i++)
        {
            pos[i - 1] = stod(c[i]);
            velo[i - 1] = stod(c[i + 3]);
        }
    }

    // Update particle position and velocity based on time step, and output position
    void update(double tm)
    {
        for (unsigned int i = 0; i < 3; i++)
        {
            velo[i] += accel[i] * tm + coll_velo_mod[i];
            pos[i] += velo[i] * tm;
        }

        std::cout << pos[0] << " " << pos[1] << " " << pos[2] << " ";

        std::fill(coll_velo_mod.begin(), coll_velo_mod.end(), 0);
        std::fill(accel.begin(), accel.end(), 0);
    }

    // Handle collision with another particle, updating velocity modification
    void collide(Particle *p, bool a)
    {
        for (unsigned int i = 0; i < 3; i++)
        {
            if (a)
            {
                coll_velo_mod[i] += ((MASS - p->MASS) / (MASS + p->MASS)) * velo[i] +
                                    ((2 * p->MASS) / (MASS + p->MASS)) * p->velo[i];
            }

            else
            {
                coll_velo_mod[i] += ((p->MASS * 2) / (MASS + p->MASS)) * p->velo[i] -
                                    ((p->MASS - MASS) / (MASS + p->MASS)) * velo[i];
            }

            coll_velo_mod[i] -= velo[i];
        }
    }
};