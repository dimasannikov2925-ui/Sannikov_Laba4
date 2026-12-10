#include "Pipe.h"
#include <iostream> 
#include <string> 
#include "Utils.h"
#include <cmath>
#include <limits>

void Pipe::SetRemontpipe(bool peremennaya)
{
    remontpipe = peremennaya;
}
bool Pipe::GetRemontpipe() const
{
    return remontpipe;
}
void Pipe::SetNamepipe(std::string peremennaya)
{
    if (!peremennaya.empty())
        namepipe = peremennaya;
}
void Pipe::SetDlinapipe(double peremennaya)
{
    if (peremennaya > 0)
        dlinapipe = peremennaya;
}

void Pipe::SetMmpipe(int peremennaya)
{
    if (chekmmpipe(peremennaya))
        mmpipe = peremennaya;
}

double Pipe::GetWeightpipe() const
{
    if (remontpipe || !std::isfinite(dlinapipe) || dlinapipe <= 0)
        return std::numeric_limits<double>::infinity();

    return dlinapipe;
}

int Pipe::GetCapacitypipe() const
{
    if (remontpipe || !std::isfinite(dlinapipe) ||
        dlinapipe <= 0 || !chekmmpipe(mmpipe))
        return 0;

    const double k = 1000000.0;

    double d = mmpipe / 1000.0;
    double l = dlinapipe * 1000.0;

    double capacity = k * std::sqrt(std::pow(d, 5) / l);

    if (capacity >= std::numeric_limits<int>::max())
        return std::numeric_limits<int>::max();

    return static_cast<int>(std::round(capacity));
}
std::string Pipe::GetNamepipe() const
{
    return namepipe;
}
double Pipe::GetDlinapipe() const
{
    return dlinapipe;
}
int Pipe::GetMmpipe() const
{
    return mmpipe;
}
std::ostream& operator<<(std::ostream& out, const Pipe& pipe)
{
    out << "Name: " << pipe.GetNamepipe() << "\n";
    out << "Dlina: " << pipe.GetDlinapipe() << "\n";
    out << "Diametr: " << pipe.GetMmpipe() << "\n";
    out << "Remont: " << pipe.GetRemontpipe() << "\n";
    out << "Weight: " << pipe.GetWeightpipe() << "\n";
    out << "Capacity: " << pipe.GetCapacitypipe() << "\n";

    return out;
}
std::istream& operator>>(std::istream& in, Pipe& pipe)
{
    std::string name;
    double dlina;
    int diametr, remont;

    in.ignore(10000, '\n');
    std::getline(in, name);
    in >> dlina >> diametr >> remont;

    if (!in || name.empty() || dlina <= 0 || !chekmmpipe(diametr) ||
        (remont != 0 && remont != 1))
    {
        in.setstate(std::ios::failbit);
        return in;
    }

    pipe.SetNamepipe(name);
    pipe.SetDlinapipe(dlina);
    pipe.SetMmpipe(diametr);
    pipe.SetRemontpipe(remont == 1);

    return in;
}

