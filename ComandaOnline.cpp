#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include<string>
#include<cstring>
#include<fstream>

using namespace std;
class Comanda {
private:
	const int idComanda;
	static int contor;
	char* client;
	float* preturi;
	int nrProduse;
	float taxaLivrare;
	public:
	//constr fara param 
		Comanda():idComanda(contor++)
		{
		this->client=new char[strlen("n\a")+1];
		strcpy(this->client,"n\a");
		this->preturi=nullptr;
		this->nrProduse=0;
		this->taxaLivrare=0;
	}
	//cu param 
		Comanda(const char* client,float* preturi,int nrProduse,float taxaLivrare) :idComanda(contor++)
		{
			if (client != nullptr)
			{
				this->client = new char[strlen(client) + 1];
				strcpy(this->client, client);
		}
			else {
				this->client = new char[strlen("n\a") + 1];
				strcpy(this->client, "n\a");
			}
			if (nrProduse > 0 && preturi != nullptr)
			{
				this->nrProduse = nrProduse;
				this->preturi=new float [nrProduse];
				for(int i=0;i<nrProduse;i++)
				this->preturi[i]=preturi[i];

			}
			else {
				this->preturi = nullptr;
				this->nrProduse = 0;
			}
			if (taxaLivrare > 0)
			{
				this->taxaLivrare = taxaLivrare;
			}
			else {
				this->taxaLivrare = 0;
			}

		}
		//cpy
		Comanda(const Comanda& c) :idComanda(contor++)
		{
		if (c.client != nullptr)
		{
			this->client = new char[strlen(c.client) + 1];
			strcpy(this->client, c.client);
		}
		else {
			this->client = new char[strlen("n\a") + 1];
			strcpy(this->client, "n\a");
		}
		if (c.nrProduse > 0 && c.preturi != nullptr)
		{
			this->nrProduse = c.nrProduse;
			this->preturi = new float[c.nrProduse];
			for (int i = 0;i < c.nrProduse;i++)
				this->preturi[i] = c.preturi[i];

		}
		else {
			this->preturi = nullptr;
			this->nrProduse = 0;
		}
		if (c.taxaLivrare > 0)
		{
			this->taxaLivrare = c.taxaLivrare;
		}
		else {
			this->taxaLivrare = 0;
		}
}
//destr 
		 virtual ~Comanda()
		{
			delete[]this->client;
			delete[]this->preturi;
}

//=
		Comanda& operator=(const Comanda& c)
		{
			if (this == &c)
			{
				return *this;
			}
			delete[]this->client;
			delete[]this->preturi;
			if (c.client != nullptr)
			{
				this->client = new char[strlen(c.client) + 1];
				strcpy(this->client, c.client);
			}
			else {
				this->client = new char[strlen("n\a") + 1];
				strcpy(this->client, "n\a");
			}
			if (c.nrProduse > 0 && c.preturi != nullptr)
			{
				this->nrProduse = c.nrProduse;
				this->preturi = new float[c.nrProduse];
				for (int i = 0;i < c.nrProduse;i++)
					this->preturi[i] = c.preturi[i];

			}
			else {
				this->preturi = nullptr;
				this->nrProduse = 0;
			}
			if (c.taxaLivrare > 0)
			{
				this->taxaLivrare = c.taxaLivrare;
			}
			else {
				this->taxaLivrare = 0;
			}
			return *this;
}
//getteri si setteri 
		const char* getClient()const
		{
			return this->client;
}
		void setClient(const char* clientNou)
		{
			if (clientNou != nullptr)
			{
				delete[]this->client;
				this->client=new char[strlen(clientNou)+1];
				strcpy(this->client,clientNou);

			}
}
		float getTaxaLivrare()const
		{
			return this->taxaLivrare;
}
		void setTaxaLivrare(float taxaLivrareNoua)
		{
			if (taxaLivrareNoua > 0)
			{
				this->taxaLivrare=taxaLivrareNoua;
			}
}
//<<
		friend ostream& operator<<(ostream& out, const Comanda& c)
		{
			out<<c.client<<" "<<c.nrProduse<<" "<<c.taxaLivrare<<" "<<c.nrProduse<<" ";
			for(int i=0;i<c.nrProduse;i++)
			out<<c.preturi[i];
			return out;
}
//op[] care returneaza pretul produsului de la un index dat si -1 daca indexul e invalid
		float operator[](int index)const
		{
		if(index<0 || index>=this->nrProduse)
			 this->preturi[index];
			 return -1;
			
}
//cast explicit la float care returneaza valoarea produselor fara taxa de livrare 
		explicit operator float()const
		{
		float suma=0;
		for(int i=0;i<nrProduse;i++)
		suma+=preturi[i];
		return suma;
		}
		
//+ care adauga un produs nou cu pret dat si returneaza o comanda noua 
		Comanda operator+ (float pretNou)const
		{
			Comanda rez(*this);
			if (pretNou > 0)
			{
				float* nou=new float[rez.nrProduse+1];
				for(int i=0;i<rez.nrProduse;i++)
				nou[i]=rez.preturi[i];
				nou[rez.nrProduse]=pretNou;
				delete[]rez.preturi;
				rez.preturi=nou;
				rez.nrProduse++;
				return rez;
			}
}
//op> 
		bool operator>(const Comanda& c)const
		{
			return (float)(*this)>(float)c;
}
//op! care ret true daca comanda nu are produse
		bool operator!()const
		{
			return nrProduse==0;
}
//++ crete taxa de livrare cu 1
//pre 
		Comanda& operator++()
		{
			taxaLivrare++;
			return *this;
}
//post 
		Comanda operator++(int)
		{
			Comanda copie=*this;
			++(*this);
			return copie;
}
//nr de produse cu pretul peste prag 
		int produseScumpe(float prag)const
		{
			int nr=0;
			for(int i=0;i<nrProduse;i++)
			if(preturi[i]>prag)
			nr++;
			return nr;
}
//fisiere text 
		friend ofstream& operator<<(ofstream& f, const Comanda& c)
		{
			f<<c.client<<endl;
			f<<c.taxaLivrare<<endl;
			f<<c.nrProduse<<endl;
			for(int i=0;i<c.nrProduse;i++)
			f<<c.preturi[i]<<endl;
			return f;

}
		friend ifstream& operator>>(ifstream& f, Comanda& c)
		{
		char buffer[100];
		f>>buffer;
		delete[]c.client;
		c.client=new char[strlen(buffer)+1];
		strcpy(c.client,buffer);
		f>>c.taxaLivrare;
		int n;
		f>>n;
		delete[]c.preturi;
		if (n > 0)
		{
			c.nrProduse=n;
			c.preturi=new float[n];
			for(int i=0;i<n;i++)
			f>>c.preturi[i];
		}
		else {
			c.nrProduse=0;
			c.preturi=nullptr;
		}
		return f;
}
//fisiere binare
		void scriereInFisiereBinare(fstream& f)const
		{
			int a=strlen(this->client);
			f.write((char*)&a,sizeof(a));
			f.write(this->client,a);
			f.write((char*)&this->taxaLivrare,sizeof(taxaLivrare));
			f.write((char*)&this->nrProduse,sizeof(this->nrProduse));
			for(int i=0;i<this->nrProduse;i++)
			f.write((char*)&this->preturi[i],sizeof(float));
}
		void citireDinFisier(fstream& f)
		{
		int a=0;
		f.read((char*)&a,sizeof(a));
		delete[]this->client;
		this->client=new char[a+1];
		f.read(this->client,a);
		this->client[a]='\0';

		f.read((char*)&this->taxaLivrare,sizeof(this->taxaLivrare));

		int n=0;
		f.read((char*)&n,sizeof(n));
		delete[]this->preturi;
		if (n > 0)
		{
			this->nrProduse=n;
			this->preturi=new float[n];
			for(int i=0;i<n;i++)
			f.read((char*)&this->preturi[i],sizeof(float));

		}
		else {
			this->nrProduse=0;
			this->preturi=nullptr;
		}

}
//functie virtuala : val produselor+taxa de livrare
		virtual double calculTotal()const
		{
			return (float)(*this)+taxaLivrare;
}

};
int Comanda::contor=0;
class ComandaExpress : public Comanda
{
private:
char* curier;
int minuteLivrare;
public:
//fara param
	ComandaExpress() :Comanda()
	{
	this->curier=new char[strlen("n/a")+1];
	strcpy(this->curier,"n\a");
	this->minuteLivrare=0;

	}
	//cu param 
	ComandaExpress(const char* client, float* preturi, int nrProduse, float taxaLivrare,const char* curier,int minuteLivrare) :Comanda(client,preturi,nrProduse,taxaLivrare)
	{
		if (curier != nullptr)
		{
			this->curier = new char[strlen(curier) + 1];
			strcpy(this->curier, curier);
	}
		else {
			curier = new char[strlen("n/a") + 1];
			strcpy(this->curier, "n\a");
		}
		if (minuteLivrare > 0)
		{
			this->minuteLivrare = minuteLivrare;
		}
		else
		{
			this->minuteLivrare = 0;
		}

	}
	//destr 
	~ComandaExpress()
	{
		delete []this->curier;
	}
	//constr de copiere 
	ComandaExpress(const ComandaExpress& c):Comanda(c)
	{
		if (c.curier != nullptr)
		{
			this->curier = new char[strlen(c.curier) + 1];
			strcpy(this->curier, c.curier);
		}
		else {
			curier = new char[strlen("n/a") + 1];
			strcpy(this->curier, "n\a");
		}
		if (c.minuteLivrare > 0)
		{
			this->minuteLivrare = c.minuteLivrare;
		}
		else
		{
			this->minuteLivrare = 0;
		}

	}
	//=
	ComandaExpress& operator=(const ComandaExpress& c)
	{
		if (this == &c)
		{
			return *this;
	}
		Comanda::operator=(c);
		delete[]this->curier;
		if (c.curier != nullptr)
		{
			this->curier = new char[strlen(c.curier) + 1];
			strcpy(this->curier, c.curier);
		}
		else {
			curier = new char[strlen("n/a") + 1];
			strcpy(this->curier, "n\a");
		}
		if (c.minuteLivrare > 0)
		{
			this->minuteLivrare = c.minuteLivrare;
		}
		else
		{
			this->minuteLivrare = 0;
		}
		return *this;
	}
	//<<
	friend ostream& operator<<(ostream& out, const ComandaExpress c)
	{
		out<<( const Comanda&)c;
		out<<c.curier<<" | "<<c.minuteLivrare<<" | "<<endl;
		return out;
	}
	//suprascrie functia virtuala ad 10% din val produselor
	double calculTotal()const
	{
		return Comanda::calculTotal() + 0.1 * (float)(*this);
	}
	//fisier text 
	friend ofstream& operator<<(ofstream& f, const ComandaExpress& c)
	{
		f<<( const Comanda& )c;
		f<<c.curier<<endl;
		f<<c.minuteLivrare<<endl;
		return f;
	}
	friend ifstream& operator<<(ifstream& f, ComandaExpress& c)
	{ 
	f>>(Comanda& )c;
	char buff[100];
	f>>buff;
	delete[]c.curier;
	c.curier=new char[strlen(buff)+1];
	strcpy(c.curier,buff);
	f>>c.minuteLivrare;
	return f;
	}

};
int main()
{ 
float p[]={23.4f,40,10.25f};
Comanda c0;
cout<<c0<<endl;
Comanda c1("Ana Pop", p, 2, 8);
cout << c1 << endl;


Comanda c2 = c1;
Comanda c3;
c3 = c1;
cout << c3 << endl;

//[]
cout<<c1[1]<<endl;
Comanda c4=c1+60;
cout<<c4<<endl;

cout<<(c4>c1);
cout<<(!c0)<<endl;
++c1;
cout<<c1.getTaxaLivrare()<<endl;
c1.setTaxaLivrare(34.3f);
cout<<c1.getClient()<<endl;
c1.setClient("ana");

cout<<c1.produseScumpe(20)<<endl;

ofstream fout("comanda.txt");
fout<<c1;
fout.close();

ifstream fin("comanda.txt");
fin >> c1;
fin.close();

fstream fb("comanda.bin", ios::out | ios::binary);
c1.scriereInFisiereBinare(fb);
fb.close();
Comanda c6;
fb.open("comanda.bin", ios::in | ios::binary);
c6.citireDinFisier(fb);
fb.close();
cout << c6 << endl;

ComandaExpress e1("Radu Ion", p, 1, 8, "Mihai", 30);
cout << e1 << endl;
ComandaExpress e2 = e1;
ComandaExpress e3;
e3 = e1;
cout << e3 << endl;


ofstream foutE("express.txt");
foutE << e1;
foutE.close();
ComandaExpress e4;
ifstream finE("express.txt");
finE >> e4;
finE.close();
cout << e4 << endl;


}

