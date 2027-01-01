/* n-body: specification in joulemark/samples, tasks/n-body/README.md */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define BODIES 5
#define PI 3.141592653589793
#define SOLAR_MASS (4 * PI * PI)
#define DAYS 365.24

typedef struct {
    double x, y, z, vx, vy, vz, mass;
} Body;

static Body bodies[BODIES] = {
    {0, 0, 0, 0, 0, 0, SOLAR_MASS},
    {4.84143144246472090230e+00, -1.16032004402742838667e+00, -1.03622044471123109046e-01,
     1.66007664274403694446e-03 * DAYS, 7.69901118419740425324e-03 * DAYS, -6.90460016972063023101e-05 * DAYS,
     9.54791938424326608520e-04 * SOLAR_MASS},
    {8.34336671824457987394e+00, 4.12479856412430479406e+00, -4.03523417114321381049e-01,
     -2.76742510726862411508e-03 * DAYS, 4.99852801234917238300e-03 * DAYS, 2.30417297573763929095e-05 * DAYS,
     2.85885980666130812415e-04 * SOLAR_MASS},
    {1.28943695621391309888e+01, -1.51111514016986304036e+01, -2.23307578892655723434e-01,
     2.96460137564761618235e-03 * DAYS, 2.37847173959480950905e-03 * DAYS, -2.96589568540237561939e-05 * DAYS,
     4.36624404335156298450e-05 * SOLAR_MASS},
    {1.53796971148509165022e+01, -2.59193146099879641042e+01, 1.79258772950371181309e-01,
     2.68067772490389322440e-03 * DAYS, 1.62824170038242295068e-03 * DAYS, -9.51592254519715870471e-05 * DAYS,
     5.15138902046611451319e-05 * SOLAR_MASS},
};

static void offset_momentum(void)
{
    double px = 0, py = 0, pz = 0;
    for (int i = 0; i < BODIES; i++) {
        px += bodies[i].vx * bodies[i].mass;
        py += bodies[i].vy * bodies[i].mass;
        pz += bodies[i].vz * bodies[i].mass;
    }
    bodies[0].vx = -px / SOLAR_MASS;
    bodies[0].vy = -py / SOLAR_MASS;
    bodies[0].vz = -pz / SOLAR_MASS;
}

static double energy(void)
{
    double e = 0;
    for (int i = 0; i < BODIES; i++) {
        const Body *b = &bodies[i];
        e += 0.5 * b->mass * (b->vx * b->vx + b->vy * b->vy + b->vz * b->vz);
        for (int j = i + 1; j < BODIES; j++) {
            double dx = b->x - bodies[j].x, dy = b->y - bodies[j].y, dz = b->z - bodies[j].z;
            e -= b->mass * bodies[j].mass / sqrt(dx * dx + dy * dy + dz * dz);
        }
    }
    return e;
}

static void advance(double dt)
{
    for (int i = 0; i < BODIES; i++) {
        for (int j = i + 1; j < BODIES; j++) {
            Body *a = &bodies[i], *b = &bodies[j];
            double dx = a->x - b->x, dy = a->y - b->y, dz = a->z - b->z;
            double d2 = dx * dx + dy * dy + dz * dz;
            double mag = dt / (d2 * sqrt(d2));
            a->vx -= dx * b->mass * mag;
            a->vy -= dy * b->mass * mag;
            a->vz -= dz * b->mass * mag;
            b->vx += dx * a->mass * mag;
            b->vy += dy * a->mass * mag;
            b->vz += dz * a->mass * mag;
        }
    }
    for (int i = 0; i < BODIES; i++) {
        bodies[i].x += dt * bodies[i].vx;
        bodies[i].y += dt * bodies[i].vy;
        bodies[i].z += dt * bodies[i].vz;
    }
}

int main(int argc, char **argv)
{
    if (argc != 2)
        return 2;
    char *end;
    long steps = strtol(argv[1], &end, 10);
    if (*end != '\0' || steps < 1 || steps > 1000000000L)
        return 2;

    offset_momentum();
    printf("%.9f\n", energy());
    for (long s = 0; s < steps; s++)
        advance(0.01);
    printf("%.9f\n", energy());
    return 0;
}
