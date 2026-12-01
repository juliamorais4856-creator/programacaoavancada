#include "../header/Sculptor.h"
#include "../header/FiguraGeometrica.h"
#include "../header/PutVoxel.h"
#include "../header/CutVoxel.h"
#include "../header/PutBox.h"
#include "../header/CutBox.h"
#include "../header/PutSphere.h"
#include "../header/CutSphere.h"
#include "../header/PutEllipsoid.h"
#include "../header/CutEllipsoid.h"

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>

using namespace std;

int main()
{
    ifstream arquivo("figuras.txt");
    if (!arquivo.is_open())
    {
    cout << "Erro ao abrir o arquivo!" << endl;
    return 1;
    }

    string linha;

    vector<FiguraGeometrica*> figuras;

    int nx = 0, ny = 0, nz = 0;

    while (getline(arquivo, linha))
    {
        stringstream ss(linha);

        string comando;

        ss >> comando;

        if (comando == "dim")
        {
            ss >> nx >> ny >> nz;
        }

        else if (comando == "putvoxel")
        {
            int x, y, z;
            float r, g, b, a;

            ss >> x >> y >> z;
            ss >> r >> g >> b >> a;

            PutVoxel* figura = new PutVoxel(
                x, y, z,
                r, g, b, a
            );

            figuras.push_back(figura);
        }

        else if (comando == "putbox")
        {
            int x0, x1;
            int y0, y1;
            int z0, z1;

            float r, g, b, a;

            ss >> x0 >> x1;
            ss >> y0 >> y1;
            ss >> z0 >> z1;
            ss >> r >> g >> b >> a;

            PutBox* figura = new PutBox(
                x0, x1,
                y0, y1,
                z0, z1,
                r, g, b, a
            );

            figuras.push_back(figura);
        }

        else if (comando == "cutvoxel")
        {
            int x, y, z;

            ss >> x >> y >> z;

            CutVoxel* figura = new CutVoxel(x, y, z);

            figuras.push_back(figura);
        }

        else if (comando == "cutbox")
        {
            int x0, x1;
            int y0, y1;
            int z0, z1;

            ss >> x0 >> x1;
            ss >> y0 >> y1;
            ss >> z0 >> z1;

            CutBox* figura = new CutBox(
            x0, x1,
            y0, y1,
            z0, z1);

            figuras.push_back(figura);
        }

        else if (comando == "putsphere")
        {
            int xcenter, ycenter, zcenter;
            int radius;

            float r, g, b, a;

            ss >> xcenter >> ycenter >> zcenter;
            ss >> radius;
            ss >> r >> g >> b >> a;

            PutSphere* figura = new PutSphere(
            xcenter, ycenter, zcenter,
            radius,
            r, g, b, a);

            figuras.push_back(figura);
        }

        else if (comando == "cutsphere")
        {
            int xcenter, ycenter, zcenter;
            int radius;

            ss >> xcenter >> ycenter >> zcenter;
            ss >> radius;

            CutSphere* figura = new CutSphere(
            xcenter, ycenter, zcenter,
            radius);

            figuras.push_back(figura);
        }

        else if (comando == "putellipsoid")
        {
            int xcenter, ycenter, zcenter;
            int rx, ry, rz;

            float r, g, b, a;

            ss >> xcenter >> ycenter >> zcenter;
            ss >> rx >> ry >> rz;
            ss >> r >> g >> b >> a;

            PutEllipsoid* figura = new PutEllipsoid(
            xcenter, ycenter, zcenter,
            rx, ry, rz,
            r, g, b, a);

            figuras.push_back(figura);
        }

        else if (comando == "cutellipsoid")
        {
            int xcenter, ycenter, zcenter;
            int rx, ry, rz;

            ss >> xcenter >> ycenter >> zcenter;
            ss >> rx >> ry >> rz;

            CutEllipsoid* figura = new CutEllipsoid(
            xcenter, ycenter, zcenter,
            rx, ry, rz);

            figuras.push_back(figura);
        }
    }

    arquivo.close();

    if (nx <= 0 || ny <= 0 || nz <= 0)
    {
    cout << "Dimensoes invalidas ou nao informadas!" << endl;
    return 1;
    }

    Sculptor t(nx, ny, nz);

    for (FiguraGeometrica* figura : figuras)
    {
        figura->draw(t);
    }

    for (FiguraGeometrica* figura : figuras)
    {
    delete figura;
    }

    t.writeOFF("arquivo.off");

    return 0;
}