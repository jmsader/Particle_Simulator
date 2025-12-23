#include <iostream>
#include <sstream>
#include "Particle.cpp"
#include <set>

// Forward declarations for setup and resolve_two functions
void setup(std::set<Particle *> &particles);
void resolve_two(Particle *a, Particle *b, std::set<Particle *> &parts, double tm);

// Main function: entry point for the simulation program
int main(int argc, char *argv[])
{
    // Time multiplier from command-line argument
    const double TIME_MULT = std::stod(argv[2]);
    // Set of particles in the simulation
    std::set<Particle *> particles; // resize

    // Initialize particles from input
    setup(particles);

    // Number of simulation loops from command-line argument
    unsigned int loops = std::stoi(argv[1]);
    // Run the simulation for the specified number of loops
    for (unsigned int i = 0; i < loops; i++)
    {
        // Check for collisions and apply forces between all pairs of particles
        for (auto a = particles.begin(); a != particles.end(); a++)
        {
            for (auto b = std::next(a); b != particles.end(); b++)
            {
                resolve_two(*a, *b, particles, TIME_MULT);
            }
        }

        // Update each particle's position and velocity
        for (auto &particle : particles)
        {
            particle->update(TIME_MULT);
        }

        std::cout << '\n';
    }

    // Clean up dynamically allocated particles
    for (auto &p : particles)
    {
        delete p;
    }
}

// Setup function: read particle data from stdin and create Particle objects
void setup(std::set<Particle *> &particles)
{
    std::string line;
    // Read lines from input until EOF
    while (getline(std::cin, line))
    {
        std::istringstream in(line);
        std::vector<std::string> construct(10); // # params
        std::string attr;
        // Parse attributes from the line
        for (unsigned int i = 0; i < construct.size(); i++) // #params
        {
            in >> attr;
            construct[i] = attr;
        }

        // Create and add a new Particle to the set
        particles.emplace(new Particle(construct));
    }

    // Output particle names
    for (auto &particle : particles)
    {
        std::cout << particle->NAME << " ";
    }
    std::cout << std::endl;

    // Output particle radii
    for (auto &particle : particles)
    {
        std::cout << particle->RADIUS << " ";
    }
    std::cout << std::endl;
}

// Resolve interactions between two particles: check for collision and apply gravitational/electrostatic forces
void resolve_two(Particle *a, Particle *b, std::set<Particle *> &parts, double tm)
{
    // Calculate position differences
    std::vector<double> deltas(3);
    for (unsigned int i = 0; i < 3; i++)
    {
        deltas[i] = b->pos[i] - a->pos[i];
    }

    // Check if particles are colliding based on radii
    bool collision = true;
    for (unsigned int i = 0; i < 3; i++)
    {
        if ((abs(deltas[i]) > a->RADIUS + b->RADIUS))
        {
            collision = false;
            break;
        }
    }

    // If colliding, apply collision velocity changes
    if (collision)
    {
        a->collide(b, true);
        b->collide(a, false);
    }

    // Constants for gravitational and electrostatic forces
    const double G = 6.67430e-11;
    const double K = 8.99e9;

    // Calculate distance magnitude and force magnitude (gravitational minus electrostatic)
    double r_mag = sqrt(pow(deltas[0], 2) + pow(deltas[1], 2) + pow(deltas[2], 2));
    double force_mag = ((G * b->MASS * a->MASS) - (K * a->charge * b->charge)) / (pow(r_mag, 2)); // is '-' correct?

    // Calculate unit vector and apply accelerations
    std::vector<double> r(3);
    for (unsigned int i = 0; i < 3; i++)
    {
        r[i] = deltas[i] / r_mag;

        a->accel[i] += (force_mag * r[i] / a->MASS);
        b->accel[i] -= (force_mag * r[i] / b->MASS);
    }
}