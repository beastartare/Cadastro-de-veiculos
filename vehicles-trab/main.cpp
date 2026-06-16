#include "classv.cpp"


int main()
{
    int option,answer,i;
    vector<Vehicle*> Vehicles;
    vector<int>ControlClass; //utilizado para controlar qual classe foi instanciada
    string placa, modelo,cidade,aux,tipo;
    double quilometragem,combustivel,atributo,distancia;


    ifstream filereader("vehicles.txt");

    if(filereader.is_open())
    {

        while(getline(filereader,aux))
        {


            if(aux.find("Tipo: ")!=std::string::npos)
            {
                //armazena o "controle" para saber qual classe deve ser instanciada
                tipo = aux;
                getline(filereader, aux);
                //variaveis recebem os valores que vão como argumento dos construtores (atributos)
                placa = aux;
                getline(filereader, aux);
                modelo = aux;
                getline(filereader, aux);
                quilometragem = stod(aux);
                getline(filereader, aux);
                combustivel = stod(aux);
                getline(filereader, aux);
                atributo = stod(aux);

                //checando qual em qual classe o objeto deve ser instanciado
                if(tipo=="Tipo: 1")
                {
                    Car *vehicle1 = new Car(placa,modelo,quilometragem,atributo);
                    Vehicles.push_back(vehicle1);
                    ControlClass.push_back(1);

                }
                if(tipo=="Tipo: 2")
                {

                    Bus *vehicle2 = new Bus(placa,modelo,quilometragem,atributo);
                    Vehicles.push_back(vehicle2);
                    ControlClass.push_back(2);

                }
                if(tipo=="Tipo: 3")
                {
                    LightTruck *vehicle3 = new LightTruck(placa,modelo,quilometragem,atributo);
                    Vehicles.push_back(vehicle3);
                    ControlClass.push_back(3);

                }
                if(tipo=="Tipo: 4")
                {
                    HeavyTruck *vehicle4= new HeavyTruck(placa,modelo,quilometragem,atributo);
                    Vehicles.push_back(vehicle4);
                    ControlClass.push_back(4);

                }
                //checando se há cadastro de rotas
                getline(filereader,aux);
                if(aux.find("Cidades:")!=std::string::npos)
                {
                    getline(filereader,aux);

                    //"..." serve como controle de quando as cidades acabam
                    while(aux!="...")
                    {
                        cidade = aux;
                        getline(filereader,aux);
                        distancia = stod(aux);

                        for(i=0;i<Vehicles.size();i++)
                        {
                            if(Vehicles.at(i)->GetPlaca()==placa)
                            {
                                Vehicles.at(i)->Rotas(cidade,distancia,combustivel);
                            }
                        }
                        //como o valor do combustivel é armazena em uma unica variavel, após chamar o metodo Rotas pela primeira vez, atribuio zero
                        combustivel = 0;
                        getline(filereader,aux);
                    }
                }
            }
        }
    }

    filereader.close();

    do
    {
        option = menu();

        if(option==1)
        {

            cout << "(1-Car, 2-Bus, 3-LightTruck, 4-HeavyTruck)" <<endl;
            cin >> answer;
            getchar();
            cout <<"Numero da placa: "<<endl;
            getline(cin,placa);
            cout <<"Modelo: "<<endl;
            getline(cin,modelo);
            cout <<"quilometragem(km): "<<endl;
            cin>>quilometragem;

            if(answer==1)
            {
                cout << "Entre com a potencia do motor (cv)"<<endl;
                cin>>atributo;
                Car *vehicle1 = new Car(placa,modelo,quilometragem,atributo);
                Vehicles.push_back(vehicle1);
                ControlClass.push_back(1);

                continue;
            }
            if(answer==2)
            {
                cout << "Entre com a capacidade de passageiros (lugares)"<<endl;
                cin>>atributo;
                Bus *vehicle2 = new Bus(placa,modelo,quilometragem,atributo);
                Vehicles.push_back(vehicle2);
                ControlClass.push_back(2);

                continue;
            }
            if(answer==3)
            {
                cout << "Entre com o comprimento do veiculo (m)"<<endl;
                cin>>atributo;
                LightTruck *vehicle3 = new LightTruck(placa,modelo,quilometragem,atributo);
                Vehicles.push_back(vehicle3);
                ControlClass.push_back(3);

                continue;
            }
            if(answer==4)
            {
                cout << "Entre com a carga do veiculo (kg)"<<endl;
                cin>>atributo;
                HeavyTruck *vehicle4= new HeavyTruck(placa,modelo,quilometragem,atributo);
                Vehicles.push_back(vehicle4);
                ControlClass.push_back(4);

                continue;
            }
            else
            {
                cout << "opcao indisponivel" <<endl;
            }

            continue;
        }
        if(option==2)
        {
            cout << "Entre com a placa do veiculo:"<<endl;
            getline(cin,placa);
            for(i=0;i<Vehicles.size();i++)
            {
                if(placa==Vehicles.at(i)->GetPlaca())
                {
                    cout << "digite o nome da cidade: " <<endl;
                    getline(cin,cidade);
                    cout <<"distancia percorrida (km)" <<endl;
                    cin>>distancia;
                    cout <<"combustivel utilizado (L)" <<endl;
                    cin>>combustivel;

                    Vehicles.at(i)->Rotas(cidade,distancia,combustivel);
                }

            }

            continue;
        }
        if(option==3)
        {
            cout << "Placa Descricao Odometro-Inicial(km) Kilometragem(km) Cosumo-Medio(km/L)" <<endl;

            for(i=0;i<Vehicles.size();i++)
            {
                cout << Vehicles.at(i)->ToString() <<endl;
            }
            continue;

        }
        if(option==4)
        {
            cout << "Entre com a placa do veiculo:"<<endl;
            getline(cin,placa);
            for(i=0;i<Vehicles.size();i++)
            {
                if(placa==Vehicles.at(i)->GetPlaca())
                {
                    cout <<Vehicles.at(i)->GetRotas() <<endl;
                }
            }

            continue;
        }
        if(option==0)
        {
            //salvando em arquivo
            ofstream fout("vehicles.txt");

            if(fout.is_open())
            {
                for(i=0;i<ControlClass.size();i++)
                {
                    fout << "Tipo: " << ControlClass.at(i) << "\n" << Vehicles.at(i)->Import()<<endl;
                }
            }

            fout.close();
            break;
        }
        else
        {
            cout << "opcao indisponivel" <<endl;
        }


    }while(option!=0);


    //limpando a memoria
    for(i=0;i<Vehicles.size();i++)
    {
        delete Vehicles.at(i);
    }

    Vehicles.clear();


    return 0;
}
