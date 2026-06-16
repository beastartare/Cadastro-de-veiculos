#include <iostream>
#include <vector>
#include <sstream>
#include <string>
#include <fstream>
#include <algorithm>

using namespace std;

class Vehicle
{
    protected:
    string m_placa;
    string m_modelo;
    double m_quilometragem;
    double m_km_inicial;
    vector<string>m_cidades;
    vector<double>m_distancias;
    double m_combustivel;

    public:
        Vehicle();
        Vehicle(string placa, string modelo, double quilometragem);
        double Consumo() const;
        void Rotas(string cidade, double km, double combustivel);
        virtual string ToString() const;
        string GetPlaca() const;
        virtual string Import()const;
        string GetRotas()const;
        string GetCity()const;
        virtual ~Vehicle(){};

};

class Car : public Vehicle
{
private:
    double m_potencia;

public:
    Car(string placa, string modelo, double quilometragem, double potencia):Vehicle(placa,modelo,quilometragem),m_potencia(potencia){};
    string ToString()const override;
    string Import()const override;

};
class Bus : public Vehicle
{
private:
    double m_qtd_passageiros;
public:
    Bus(string placa, string modelo, double quilometragem,double qtd_passageiros):Vehicle(placa,modelo,quilometragem),m_qtd_passageiros(qtd_passageiros){};
    string ToString()const override;
    string Import()const override;
};
class LightTruck : public Vehicle
{
private:
    double m_comprimento;

public:
    LightTruck(string placa, string modelo, double quilometragem, double comprimento):Vehicle(placa,modelo,quilometragem),m_comprimento(comprimento){};
    string ToString()const override;
    string Import()const override;
};
class HeavyTruck : public Vehicle
{
private:
    double m_carga;

public:
    HeavyTruck(string placa, string modelo, double quilometragem, double carga):Vehicle(placa,modelo,quilometragem),m_carga(carga){};
    string ToString()const override;
    string Import()const override;
};

int menu();
