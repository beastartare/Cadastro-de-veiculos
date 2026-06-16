#include "classv.hpp"

int menu()
{
    int op;

    cout << "UFSC VEHICLE MANAGER SYSTEM (UVMS)" << endl;
    cout << "-----------------------------------" << endl;
    cout << "1. Cadastrar novo veiculo" << endl;
    cout << "2. Cadastrar viagem para um veiculo" << endl;
    cout << "3. Mostrar relatorios (geral)" << endl;
    cout << "4. Pesquisar veiculo" << endl;
    cout << "0. Quit" << endl;
    cin >> op;
    getchar();

    return op;
}
Vehicle::Vehicle()
{
    m_placa = "";
    m_modelo = "";
    m_quilometragem = 0;
    m_km_inicial = 0;
    m_combustivel = 0;
}
Vehicle::Vehicle(string placa, string modelo, double quilometragem):Vehicle()
{
    m_placa = placa;
    m_modelo = modelo;
    m_quilometragem = quilometragem;
    m_km_inicial = quilometragem;
}
string Vehicle::ToString() const
{
    stringstream sst;

    sst << m_km_inicial << " " << m_quilometragem << " " << Consumo();

    return sst.str();
}
string Vehicle::GetPlaca() const
{
    return m_placa;
}
void Vehicle::Rotas(string cidade, double km, double combustivel)
{
    m_cidades.push_back(cidade);
    m_quilometragem +=km;
    m_combustivel +=combustivel;
    m_distancias.push_back(km);
}
string Vehicle::Import()const
{
    stringstream sst;
    sst << m_placa << endl << m_modelo << endl << m_km_inicial << endl << m_combustivel;
    return sst.str();
}
string Car::Import()const
{
    stringstream sst;
    sst << Vehicle::Import() << endl << m_potencia<< endl << GetCity();
    return sst.str();
}
string Bus::Import()const
{
    stringstream sst;
    sst << Vehicle::Import() << endl << m_qtd_passageiros << endl << GetCity();
    return sst.str();
}
string LightTruck::Import()const
{
    stringstream sst;
    sst << Vehicle::Import() << endl << m_comprimento << endl << GetCity();
    return sst.str();
}
string HeavyTruck::Import()const
{
    stringstream sst;
    sst << Vehicle::Import() << endl << m_carga << endl << GetCity();
    return sst.str();
}

string Car::ToString() const
{
    stringstream sst;
    sst << m_potencia;
    return m_placa + " " + m_modelo + "-" + sst.str() + "(cv) " + Vehicle::ToString();
}
string Bus::ToString() const
{
    stringstream sst;
    sst << m_qtd_passageiros;
    return m_placa + " " + m_modelo + "-" +sst.str()+"(lugares) " + Vehicle::ToString();
}
string LightTruck::ToString() const
{
    stringstream sst;
    sst << m_comprimento;
    return m_placa +" " + m_modelo + "-" + sst.str() + "(m) " +Vehicle::ToString();
}
string HeavyTruck::ToString() const
{
    stringstream sst;
    sst << m_carga;
    return m_placa + " " + m_modelo + "-" + sst.str() + "(kg) " + Vehicle::ToString();
}
string Vehicle::GetRotas()const
{
    string aux = m_placa + " " + m_modelo + " ";
    string city;
    size_t i;
    stringstream sst;

    for(i=0;i<m_cidades.size();i++)
    {
        city += m_cidades.at(i) + " " + to_string(m_distancias.at(i)) + "\n";
    }
    return aux + Vehicle::ToString() + "\nCidades  Distancia(km) \n" + city;
}
double Vehicle::Consumo() const
{
    if(m_combustivel!=0)
    {
        return m_quilometragem/m_combustivel;
    }
    return 0;
}
string Vehicle::GetCity()const
{
    string aux;
    stringstream sst;

    for(size_t i=0;i<m_cidades.size();i++)
    {
        if(i==0)
        {
            aux="Cidades:\n";
        }
        aux += m_cidades.at(i) + "\n";
        aux += to_string(m_distancias.at(i)) + "\n";

        if(i==(m_cidades.size()-1))
        {
            aux+="...";
        }
    }

    return aux;
}

