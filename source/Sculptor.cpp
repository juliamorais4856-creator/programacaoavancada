#include "../header/Sculptor.h"
#include <fstream>

Sculptor::Sculptor(int _nx, int _ny, int _nz)
{
    nx = _nx;
    ny = _ny;
    nz = _nz;

    v.resize(nx);

    for (int i = 0; i < nx; i++) {
        v[i].resize(ny);

        for (int j = 0; j < ny; j++) {
            v[i][j].resize(nz);

            for (int k = 0; k < nz; k++) {
                v[i][j][k].isOn = false;
            }
        }
    }
}

Sculptor::~Sculptor()
{
    v.clear();
}

void Sculptor::setColor(float r, float g, float b, float a) {

    this->r = r;
    this->g = g;
    this->b = b;
    this->a = a;
}

void Sculptor::putVoxel(int x, int y, int z)
{
    if (x >= 0 && x < nx &&
        y >= 0 && y < ny &&
        z >= 0 && z < nz) {

        v[x][y][z].isOn = true;

        v[x][y][z].r = r;
        v[x][y][z].g = g;
        v[x][y][z].b = b;
        v[x][y][z].a = a;
    }
}

void Sculptor::cutVoxel(int x, int y, int z)
{
    if (x >= 0 && x < nx &&
        y >= 0 && y < ny &&
        z >= 0 && z < nz) {

        v[x][y][z].isOn = false;
    }
}

void Sculptor::putBox(int x0, int x1,
                      int y0, int y1,
                      int z0, int z1)
{
    for (int i = x0; i <= x1; i++) {
        for (int j = y0; j <= y1; j++) {
            for (int k = z0; k <= z1; k++) {
                putVoxel(i, j, k);
            }
        }
    }
}

void Sculptor::cutBox(int x0, int x1,
                      int y0, int y1,
                      int z0, int z1)
{
    for (int i = x0; i <= x1; i++) {
        for (int j = y0; j <= y1; j++) {
            for (int k = z0; k <= z1; k++) {
                cutVoxel(i, j, k);
            }
        }
    }
}

void Sculptor::putSphere(int xcenter, int ycenter, int zcenter,
                         int radius)
{
    for (int x = xcenter - radius; x <= xcenter + radius; x++) {
        for (int y = ycenter - radius; y <= ycenter + radius; y++) {
            for (int z = zcenter - radius; z <= zcenter + radius; z++) {

                if ((x - xcenter) * (x - xcenter) +
                    (y - ycenter) * (y - ycenter) +
                    (z - zcenter) * (z - zcenter)
                    <= radius * radius) {

                    putVoxel(x, y, z);
                }
            }
        }
    }
}

void Sculptor::cutSphere(int xcenter, int ycenter, int zcenter,
                         int radius)
{
    for (int x = xcenter - radius; x <= xcenter + radius; x++) {
        for (int y = ycenter - radius; y <= ycenter + radius; y++) {
            for (int z = zcenter - radius; z <= zcenter + radius; z++) {

                if ((x - xcenter) * (x - xcenter) +
                    (y - ycenter) * (y - ycenter) +
                    (z - zcenter) * (z - zcenter)
                    <= radius * radius) {

                    cutVoxel(x, y, z);
                }
            }
        }
    }
}

void Sculptor::putEllipsoid(int xcenter, int ycenter, int zcenter,
                            int rx, int ry, int rz)
{
    for (int x = xcenter - rx; x <= xcenter + rx; x++) {
        for (int y = ycenter - ry; y <= ycenter + ry; y++) {
            for (int z = zcenter - rz; z <= zcenter + rz; z++) {

                float dx = (float)(x - xcenter) / rx;
                float dy = (float)(y - ycenter) / ry;
                float dz = (float)(z - zcenter) / rz;

                if (dx * dx + dy * dy + dz * dz <= 1.0) {
                    putVoxel(x, y, z);
                }
            }
        }
    }
}

void Sculptor::cutEllipsoid(int xcenter, int ycenter, int zcenter,
                            int rx, int ry, int rz)
{
    for (int x = xcenter - rx; x <= xcenter + rx; x++) {
        for (int y = ycenter - ry; y <= ycenter + ry; y++) {
            for (int z = zcenter - rz; z <= zcenter + rz; z++) {

                float dx = (float)(x - xcenter) / rx;
                float dy = (float)(y - ycenter) / ry;
                float dz = (float)(z - zcenter) / rz;

                if (dx * dx + dy * dy + dz * dz <= 1.0) {
                    cutVoxel(x, y, z);
                }
            }
        }
    }
}

void Sculptor::writeOFF(string filename)
{
    ofstream fout(filename);

    if (!fout.is_open()) {
        return;
    }

    int nvoxels = 0;

    // conta quantos voxels estão ligados
    for (int x = 0; x < nx; x++) {
        for (int y = 0; y < ny; y++) {
            for (int z = 0; z < nz; z++) {
                if (v[x][y][z].isOn) {
                    nvoxels++;
                }
            }
        }
    }

    int nvertices = nvoxels * 8;
    int nfaces = nvoxels * 6;

    fout << "OFF\n";
    fout << nvertices << " " << nfaces << " 0\n";

    int index = 0;

    // escreve os vértices
    for (int x = 0; x < nx; x++) {
        for (int y = 0; y < ny; y++) {
            for (int z = 0; z < nz; z++) {

                if (v[x][y][z].isOn) {

                    fout << x     << " " << y     << " " << z     << "\n";
                    fout << x + 1 << " " << y     << " " << z     << "\n";
                    fout << x + 1 << " " << y + 1 << " " << z     << "\n";
                    fout << x     << " " << y + 1 << " " << z     << "\n";

                    fout << x     << " " << y     << " " << z + 1 << "\n";
                    fout << x + 1 << " " << y     << " " << z + 1 << "\n";
                    fout << x + 1 << " " << y + 1 << " " << z + 1 << "\n";
                    fout << x     << " " << y + 1 << " " << z + 1 << "\n";
                }
            }
        }
    }

    // escreve as faces
    index = 0;

    for (int x = 0; x < nx; x++) {
        for (int y = 0; y < ny; y++) {
            for (int z = 0; z < nz; z++) {

                if (v[x][y][z].isOn) {

                    fout << "4 "
                         << index     << " "
                         << index + 1 << " "
                         << index + 2 << " "
                         << index + 3 << " "
                         << v[x][y][z].r << " "
                         << v[x][y][z].g << " "
                         << v[x][y][z].b << "\n";

                    fout << "4 "
                         << index + 4 << " "
                         << index + 7 << " "
                         << index + 6 << " "
                         << index + 5 << " "
                         << v[x][y][z].r << " "
                         << v[x][y][z].g << " "
                         << v[x][y][z].b << "\n";

                    fout << "4 "
                         << index     << " "
                         << index + 4 << " "
                         << index + 5 << " "
                         << index + 1 << " "
                         << v[x][y][z].r << " "
                         << v[x][y][z].g << " "
                         << v[x][y][z].b << "\n";

                    fout << "4 "
                         << index + 1 << " "
                         << index + 5 << " "
                         << index + 6 << " "
                         << index + 2 << " "
                         << v[x][y][z].r << " "
                         << v[x][y][z].g << " "
                         << v[x][y][z].b << "\n";

                    fout << "4 "
                         << index + 2 << " "
                         << index + 6 << " "
                         << index + 7 << " "
                         << index + 3 << " "
                         << v[x][y][z].r << " "
                         << v[x][y][z].g << " "
                         << v[x][y][z].b << "\n";

                    fout << "4 "
                         << index + 4 << " "
                         << index     << " "
                         << index + 3 << " "
                         << index + 7 << " "
                         << v[x][y][z].r << " "
                         << v[x][y][z].g << " "
                         << v[x][y][z].b << "\n";

                    index += 8;
                }
            }
        }
    }

    fout.close();
}