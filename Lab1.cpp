#include "Wybor.h"

using namespace std;

/*
* Uwaga: Zadania kod rozwiazania zaania umieszczać pomiędzy #ifdef a #endif. 
*/

#ifdef Zad_1_1

#include "lab1_zad1_wektor.h"

int main()
{
	Wektor wektor = Wektor::to_wektor(liczba_zespolona(2.0));
	std::cout << "Wektor: \n x: " << wektor.getDX() << " , y: " << wektor.getDY();
	liczba_zespolona l1(2.0, 1.0);
	liczba_zespolona l2(2.0, 3.0);
	std::cout << "\ndodawanie: " << l1 + l2 << "\nodejmowanie: " << l1 - l2
		<< "\nmnozenie: " << l1 * l2 << "\ndzielenie: " << l1 / l2;
}

#endif

#ifdef Zad_1_2



enum class Studia { stacjonarne, niestacjonarne };
enum class Stopien { inzynierski, magisterski };
enum class StopienNaukowy { mgr, dr, dr_hab, prof };

class Katedra
{
protected:
	char m_nazwa[100] = "";
public:
	Katedra(const char* nazwa) { setNazwa(nazwa); }
	void setNazwa(const char* nazwa) { strncpy(m_nazwa, nazwa, 100); }
	const char* getNazwa() const { return m_nazwa; }
};

class Kierunek
{
protected:
	char m_nazwa[100] = "";
public:
	Kierunek(const char* nazwa) { setNazwa(nazwa); }
	void setNazwa(const char* nazwa) { strncpy(m_nazwa, nazwa, 100); }
	const char* getNazwa() const { return m_nazwa; }

	bool operator == (const Kierunek& kie) {
		return (std::strcmp(this->getNazwa(), kie.getNazwa()));
	}

	bool operator != (const Kierunek& kie) {
		return (!std::strcmp(this->getNazwa(), kie.getNazwa()));
	}
};

class Osoba
{
protected:
	char m_imie[30] = "";
	char m_nazwisko[40] = "";
	int m_wiek = 18;
public:
	Osoba(Osoba* os)
	{
		setImie(os->getImie());
		setNazwisko(os->getNazwisko());
		setWiek(os->getWiek());
	}
	Osoba(const char* imie, const char* nazwisko, int wiek)
	{
		setImie(imie);
		setNazwisko(nazwisko);
		setWiek(wiek);
	}
	//do zadania
	virtual ~Osoba() {

	}
	//!do zadania
	void setImie(const char* imie) { strncpy(m_imie, imie, 30); }
	void setNazwisko(const char* nazwisko) { strncpy(m_nazwisko, nazwisko, 40); }
	void setWiek(int wiek) { m_wiek = (wiek > 0) ? wiek : 0; }

	const char* getImie() const { return m_imie; }
	const char* getNazwisko() const { return m_nazwisko; }
	int getWiek() const { return m_wiek; }
};

class Pracownik;

class Student :public Osoba
{
protected:
	Kierunek* m_kierunek = nullptr;
	int m_semestr = 1;
	Studia m_rodzajStudiow = Studia::stacjonarne;
	Stopien m_stopien = Stopien::inzynierski;
public:
	Student(Osoba& kandydat, Kierunek* kierunek, int semestr, Studia rodzaj, Stopien stopien)
		: Osoba(kandydat), m_kierunek(kierunek), m_rodzajStudiow(rodzaj), m_stopien(stopien)
	{
		setSemestr(semestr);
	}
	//do zadania

	Student (Osoba* os)
		: Osoba(*os) {}

	//!do zadania
	void setKierunek(Kierunek* kierunek) { m_kierunek = kierunek; }
	void setSemestr(int semestr) { m_semestr = (semestr > 0 && semestr < 8) ? semestr : 1; }
	void setRodzajStudiow(Studia rodzaj) { m_rodzajStudiow = rodzaj; }
	void setStopien(Stopien stopien) { m_stopien = stopien; }

	Kierunek* getKierunek() const { return m_kierunek; }
	int getSemestr() const { return m_semestr; }
	Studia getRodzajStudiow() const { return m_rodzajStudiow; }
	Stopien getStopien() const { return m_stopien; }


	//do zadania

	operator Pracownik();

	//!do zadania
};

class Pracownik : public Osoba
{
protected:
	int m_stazPracy = 0;
	Katedra* m_katedra = nullptr;
	StopienNaukowy m_stopien = StopienNaukowy::mgr;
public:
	//do zadania

	Pracownik(Osoba* os)
		: Osoba(*os) {
	}

	//do zadania
	Pracownik(Osoba& osoba, Katedra* katedra, StopienNaukowy stopien)
		:Osoba(osoba), m_katedra(katedra), m_stopien(stopien)
	{
	}

	void zwiekszStaz() { m_stazPracy++; }
	void setKatedra(Katedra* katedra) { m_katedra = katedra; }
	void setStopienNaukowy(StopienNaukowy stopien)
	{
		m_stopien = stopien;
	}

	int getStaz() const { return m_stazPracy; }
	Katedra* getKatedra() const { return m_katedra; }
	StopienNaukowy getStopienNaukowy() const { return m_stopien; }
	//do zadania

	operator Student();

	//!do zadania
};

class PracownikNaukowy : public Pracownik
{
protected:
	int m_liczbaPublikacji = 0;
public:
	PracownikNaukowy(Pracownik& pracownik)
		:Pracownik(pracownik)
	{
	}
	void zwiekszLiczbePublikacji() { m_liczbaPublikacji++; }
	int getLiczbaPublikacji() const { return m_liczbaPublikacji; }
};

class PracownikDydaktyczny : public Pracownik
{
protected:
	int m_liczbaPrzedmiotow = 0;
public:
	PracownikDydaktyczny(Pracownik& pracownik, int lp)
		: Pracownik(pracownik)
	{
		setLiczbaPrzedmiotow(lp);
	}
	void setLiczbaPrzedmiotow(int lp) { m_liczbaPrzedmiotow = (lp > 0) ? lp : 0; }
	int getLiczbePrzedmiotow() const { return m_liczbaPrzedmiotow; }
};

//do zadania

// z racji braku podzialu na pliki (zeby ulatiwc ocene zadan) postanowilem oddzielic te funkcje poniewaz inaczej kod by nie dzialal

Student::operator Pracownik() {
	Pracownik pr(dynamic_cast<Osoba*>(this));
	if (this->getStopien() == Stopien::magisterski && this->getSemestr() == 5) pr.setStopienNaukowy(StopienNaukowy::mgr);
	// tutaj widze jeszcze wywolanie funkcji archiwizujacej studenta lub usuwajacej studenta poniewaz mamy w tym momencie w pamieci
	// jedna osoba ktora jest jednoczesnie studentem i pracownikiem
	// eweutnalnie mozna zostawic jezeli pracownik chce dalej studiowac (o ile to mozliwe)
	return pr;
	// zalozenie jest takie ze studia magisterskie trwaja 2 lata i 5 semestr sygnalizuje ukonczenie ich ze stopniem magistera
	// nie widze pomyslu jak moglbym przekonwertowac inne informacje
}

Pracownik::operator Student() {
	Student st(dynamic_cast<Osoba*>(this));
	// ta sama sytuacja co z operatorem Pracownik() w klasie student
	return st;
}

void raportInstancji(Osoba* tabOsob[], size_t size) {
	int licznikOsob[5] = {};
	for (int i = 0; i < size; i++) {
		if (PracownikDydaktyczny* pd = dynamic_cast<PracownikDydaktyczny*>(tabOsob[i])) {
			licznikOsob[4]++;
			continue;
		}
		if (PracownikNaukowy* pn = dynamic_cast<PracownikNaukowy*>(tabOsob[i])) {
			licznikOsob[3]++;
			continue;
		}
		if (Pracownik* p = dynamic_cast<Pracownik*>(tabOsob[i])) {
			licznikOsob[2]++;
			continue;
		}
		if (Student* st = dynamic_cast<Student*>(tabOsob[i])) {
			licznikOsob[1]++;
			continue;
		}
		licznikOsob[0]++;
	}
	std::cout << "Osoby bez statusu: " << licznikOsob[0] << "\nStudentci: " << licznikOsob[1]
		<< "\nPracownicy: " << licznikOsob[2] << "\nPracownicy naukowi: " << licznikOsob[3]
		<< "\nPracownicy dydaktyczni: " << licznikOsob[4] << "\n";
}

std::ostream& operator << (std::ostream& str, const Osoba& os) {
	str << "Osoba: " << os.getImie() << " " << os.getNazwisko() << " wiek:" << os.getWiek();
	return str;
}

std::ostream& operator << (std::ostream& str, Pracownik& pr) {
	Osoba os(dynamic_cast<Osoba*>(&pr));

	char tablicaStopniNaukowych[4][50] = { "mgr" , "dr" , "dr_hab", "prof" };

	str << os << " staz pracy: " << pr.getStaz() << " katedra: " << pr.getKatedra() << " stopien naukowty: " << tablicaStopniNaukowych[(int)pr.getStopienNaukowy()];
	return str;
}

std::ostream& operator << (std::ostream& str, PracownikDydaktyczny& prd) {
	Pracownik pr(dynamic_cast<Pracownik*>(&prd));
	str << pr << "\nliczba przedmiotow: " << prd.getLiczbePrzedmiotow();
	return str;
}

std::ostream& operator << (std::ostream& str, PracownikNaukowy& prn) {
	Pracownik pr(dynamic_cast<Pracownik*>(&prn));
	str << pr << "\nliczba publikacji: " << prn.getLiczbaPublikacji();
	return str;
}

std::ostream& operator << (std::ostream& str, Student& st) {
	Osoba os(dynamic_cast<Osoba*>(&st));
	char tablicaStudiow[2][30] = { "stacjonarne", "niestacjonarne" };
	char tablicaStopni[2][20] = { "magisterski", "inzynierski" };
	str << os << " Kierunek: " << st.getKierunek() << " semestr: " << st.getSemestr() << " "
		<< " \nrodzaj studiow: " << tablicaStudiow[(int)st.getRodzajStudiow()] << " stopien studiow:" << tablicaStopni[(int)st.getStopien()];
	return str;
}

//!do zadania

int main()
{
	Katedra* katedra_informatyki = new Katedra("katedra informatyki");
	Katedra* katedra_transportu = new Katedra("katedra transportu");
	Kierunek* informatyka = new Kierunek("informatyka");
	Kierunek* transport = new Kierunek("transport");

	Osoba* Damian = new Osoba("Damian", "Wojcik", 19);
	Osoba* Adrian = new Osoba("Adrian", "Cios", 23);
	Osoba* Szymon = new Osoba("Szymon", "Wojcik", 19);
	Osoba* Anastazja = new Osoba("Anastazja", "Wojcik", 20);
	Osoba* Swetlana = new Osoba("Swetlana", "Trimenko", 21);
	Osoba* Dimitri = new Osoba("Dimitri", "Nowak", 22);
	Osoba* Albert = new Osoba("Albert", "Strzelecki", 25);
	Osoba* Bartek = new Osoba("Bartek", "Wojcik", 23);
	Osoba* Aleksandra = new Osoba("Aleksandra", "Wojcik", 27);
	Osoba* Lila = new Osoba("Lila", "Janik", 25);

	Osoba* Simon = new Osoba("Simon", "Mera", 19);
	Osoba* Bogdan = new Osoba("Bogdan", "Romek", 45);
	Osoba* Robert = new Osoba("Robert", "Strzala", 19);
	Osoba* Ambrozy = new Osoba("Ambrozy", "Skala", 20);
	Osoba* Rompert = new Osoba("Rompert", "Wazny", 34);
	Osoba* Donel = new Osoba("Donel", "Nowak", 42);
	Osoba* Alberto = new Osoba("Alberto", "Strzelecki", 24);
	Osoba* Bartosz = new Osoba("Bartosz", "Mickiewicz", 23);
	Osoba* Adam = new Osoba("Adam", "Razny", 27);
	Osoba* Weronika = new Osoba("Weronika", "Kundera", 17);

	Student* Student1 = new Student(*Damian, informatyka, 3, Studia::stacjonarne, Stopien::inzynierski);
	Student* Student2 = new Student(*Adrian, informatyka, 3, Studia::stacjonarne, Stopien::inzynierski);
	Student* Student3 = new Student(*Szymon, transport, 3, Studia::niestacjonarne, Stopien::inzynierski);
	Student* Student4 = new Student(*Anastazja, informatyka, 3, Studia::stacjonarne, Stopien::magisterski);
	Student* Student5 = new Student(*Swetlana, informatyka, 3, Studia::stacjonarne, Stopien::inzynierski);
	Student* Student6 = new Student(*Dimitri, transport, 3, Studia::niestacjonarne, Stopien::inzynierski);
	Student* Student7 = new Student(*Albert, informatyka, 3, Studia::stacjonarne, Stopien::inzynierski);
	Student* Student8 = new Student(*Bartek, informatyka, 3, Studia::stacjonarne, Stopien::magisterski);
	Student* Student9 = new Student(*Aleksandra, transport, 3, Studia::niestacjonarne, Stopien::inzynierski);
	Student* Student10 = new Student(*Lila, informatyka, 3, Studia::stacjonarne, Stopien::inzynierski);

	Pracownik* Prac1 = new Pracownik(*Simon, katedra_informatyki, StopienNaukowy::dr);
	Pracownik* Prac2 = new Pracownik(*Bogdan, katedra_informatyki, StopienNaukowy::dr_hab);
	Pracownik* Prac3 = new Pracownik(*Robert, katedra_informatyki, StopienNaukowy::mgr);
	Pracownik* Prac4 = new Pracownik(*Ambrozy, katedra_informatyki, StopienNaukowy::dr);
	Pracownik* Prac5 = new Pracownik(*Rompert, katedra_informatyki, StopienNaukowy::prof);
	Pracownik* Prac6 = new Pracownik(*Donel, katedra_informatyki, StopienNaukowy::dr);
	Pracownik* Prac7 = new Pracownik(*Alberto, katedra_informatyki, StopienNaukowy::mgr);
	Pracownik* Prac8 = new Pracownik(*Bartosz, katedra_informatyki, StopienNaukowy::mgr);
	Pracownik* Prac9 = new Pracownik(*Adam, katedra_informatyki, StopienNaukowy::dr_hab);
	Pracownik* Prac10 = new Pracownik(*Weronika, katedra_informatyki, StopienNaukowy::prof);

	PracownikNaukowy* PracNauk1 = new PracownikNaukowy(*Prac1);
	PracownikNaukowy* PracNauk2 = new PracownikNaukowy(*Prac2);
	PracownikNaukowy* PracNauk3 = new PracownikNaukowy(*Prac3);
	PracownikNaukowy* PracNauk4 = new PracownikNaukowy(*Prac4);
	PracownikNaukowy* PracNauk5 = new PracownikNaukowy(*Prac5);

	PracownikDydaktyczny* PracDyd1 = new PracownikDydaktyczny(*Prac6, 2);
	PracownikDydaktyczny* PracDyd2 = new PracownikDydaktyczny(*Prac7, 1);
	PracownikDydaktyczny* PracDyd3 = new PracownikDydaktyczny(*Prac8, 1);
	PracownikDydaktyczny* PracDyd4 = new PracownikDydaktyczny(*Prac9, 1);
	PracownikDydaktyczny* PracDyd5 = new PracownikDydaktyczny(*Prac10, 2);

	Osoba* TablicaOsob[20] = { Student1, Student2, Student3, Student4, Student5, Student6, Student7, Student8, Student9, Student10,
		PracNauk1, PracNauk2, PracNauk3, PracNauk4, PracNauk5, PracDyd1, PracDyd2, PracDyd3, PracDyd4, PracDyd5 };

	raportInstancji(TablicaOsob, 20);

	std::cout << *Damian << "\n" << *Student2 << "\n" << *Prac3 << "\n" << *PracDyd4 << "\n" << *PracNauk5;
	if (informatyka == transport) std::cout << "ok!";	

	//program sie konczyc wiec delete nie jest potrzebne
}

#endif

#ifdef Zad_1_3

enum class dzien_tygodnia {
	poniedzialek,
	wtorek,
	sroda,
	czwartek,
	piatek,
	sobota,
	niedziela
};

const dzien_tygodnia tab_dni[7] = {
		dzien_tygodnia::poniedzialek,
		dzien_tygodnia::wtorek,
		dzien_tygodnia::sroda,
		dzien_tygodnia::czwartek,
		dzien_tygodnia::piatek,
		dzien_tygodnia::sobota,
		dzien_tygodnia::niedziela
};

dzien_tygodnia& operator ++ (dzien_tygodnia& dzien, int) {
	dzien_tygodnia temp = dzien;
	if (dzien == dzien_tygodnia::niedziela) dzien = dzien_tygodnia::poniedzialek;
	else {
		dzien = tab_dni[(int)dzien + 1];
	}
	return temp;
}

dzien_tygodnia& operator -- (dzien_tygodnia& dzien, int) {
	dzien_tygodnia temp = dzien;
	if (dzien == dzien_tygodnia::poniedzialek) dzien = dzien_tygodnia::niedziela;
	else {
		dzien = tab_dni[(int)dzien - 1];
	}
	return temp;
}

dzien_tygodnia& operator += (dzien_tygodnia& dzien, int num) {
	int nowy_dzien = (int)dzien;
	nowy_dzien += num % 7;
	dzien = tab_dni[nowy_dzien];
	return dzien;
}

dzien_tygodnia& operator -= (dzien_tygodnia& dzien, int num) {
	int nowy_dzien = (int)dzien;
	nowy_dzien -= num % 7;
	if (nowy_dzien < 0) {
		nowy_dzien += 7;
	}
	dzien = tab_dni[nowy_dzien];
	return dzien;
}

int main()
{
	dzien_tygodnia dzien = dzien_tygodnia::czwartek;
	dzien-=6;
	std::cout << (int)dzien;
}

#endif

#ifdef Zad_1_4
class Kwadrat;
class Wektor;

class Punkt
{
	double m_x = 0.0, m_y = 0.0;
public:
	void setXY(double x, double y)
	{
		m_x = x;
		m_y = y;
	}
	double getX() const { return m_x; }
	double getY() const { return m_y; }
	Punkt(double x, double y)
		:m_x(x), m_y(y)
	{
	}
	Punkt() {
		this->setXY(0, 0);
	}
	void zWektora(const Wektor& w, int n);
	Punkt operator+(const Wektor& w);
};

class Kwadrat
{
	Punkt m_lewy_dolny, m_prawy_gorny;
	double dlugoscOdcinka() const {
		double x = this->getLewyDolny().getX() - this->getPrawyGorny().getX();
		double y = this->getLewyDolny().getY() - this->getPrawyGorny().getY();
		return std::sqrt(x * x + y * y);
	}
public:
	void setRogi(Punkt ld, Punkt pg)
	{
		m_lewy_dolny = ld;
		m_prawy_gorny = pg;
	}
	Punkt getLewyDolny() const { return m_lewy_dolny; }
	Punkt getPrawyGorny() const { return m_prawy_gorny; }
	Kwadrat(Punkt ld, Punkt pg)
		:m_lewy_dolny(ld), m_prawy_gorny(pg)
	{
	}
	//1)=================================================================(Oznaczenie zadania)
	Kwadrat(Punkt p)
		: m_lewy_dolny(p)
	{
		m_prawy_gorny.setXY(-1.0 * p.getY(), -1.0 * p.getX());
	}

	//3)=================================================================(Oznaczenie zadania)
	// We wskazowkach jest napisane ze latwo da sie obliczyc pole kwadratu po ktorym mamy porownywac
	// kwadraty ale uwazam ze jest to niepotrzebne bo wystarczy porownac przekatne tych kwadratow
	// i jezeli przekatne beda rowne to pola rowniez
	bool operator == (const Kwadrat& kw) {
		return (this->dlugoscOdcinka() == kw.dlugoscOdcinka());
	}
};

class Wektor
{
	double m_dx = 0.0, m_dy = 0.0;
public:
	void setDXY(double dx, double dy)
	{
		m_dx = dx;
		m_dy = dy;
	}
	double getDX() const { return m_dx; }
	double getDY() const { return m_dy; }
	double dlugosc() const { return sqrt(m_dx * m_dx + m_dy * m_dy); }
	Wektor(double dx, double dy)
		:m_dx(dx), m_dy(dy)
	{
	}
	static Punkt doPunktu(Wektor w, int n);

	//5)=================================================================(Oznaczenie zadania)
	Wektor(const Kwadrat& kw) 
	//zdecydowalem sie na zrobienie konsturktora w celu skonwertowania tych klas
	//poniewaz wydaje mi sie ze warto zachowac obiekt klasy Kwadrat
    //nawet po przekonwertowaniu go na wektor
	{
		this->setDXY((double)(kw.getPrawyGorny().getX() - kw.getLewyDolny().getX()),
			(double)(kw.getPrawyGorny().getY() - kw.getLewyDolny().getY()));
		//wzor na wektor stworzony z 2 punktow
	}


	//6)=================================================================(Oznaczenie zadania)
	//myslalem nad tym w ktorej klasie ta funkcje stworzyc
	//z racji tego ze te funkcje zajmuja podobne miejsce w 
	//poziomach architektury poniewaz oba raczej nie beda sie zmieniac
	//to nie moglem sie tym sugerowac
	//finalnie wybralem stworzenie tej metody tutaj z racji na intuicje
	//w wektorze jest konwersja nieformalna do wektora
	static Wektor zPunktow(const Punkt& p1, const Punkt& p2) {
		Wektor w(p2.getX() - p1.getX(), p2.getY() - p1.getY());
		double dl_odcinka = std::sqrt(w.getDX() * w.getDX()
			+ w.getDY() * w.getDY());
		if (dl_odcinka == 0) return Wektor(0, 0);
		w.setDXY(w.getDX() / dl_odcinka, w.getDY() / dl_odcinka);
		return w;
	}
};

//do zadania wektor

//2)=================================================================(Oznaczenie zadania)
Punkt Wektor::doPunktu(Wektor w, int n = 1) {
	Punkt p(0.0, 0.0);
	p.setXY(p.getX() + w.getDX() * n, p.getY() + w.getDY() * n);
	return p;
}

//do zadania punkt 

//4)=================================================================(Oznaczenie zadania)
Punkt Punkt::operator+(const Wektor& w) {
	Punkt p(this->getX(), this->getY());
	p.setXY(this->getX() + w.getDX(), this->getY() + w.getDY());
	return p;
}

//2)=================================================================(Oznaczenie zadania)
void Punkt::zWektora(const Wektor& w, int n = 1) {
	setXY(w.getDX() * n, w.getDY() * n);
}

class testy {
private:
	double epsilon = 1e-6;
public:
	void test_konwersja_punkt_kwadrat_1() {
		Punkt p(2.0, 3.0);
		Kwadrat kw(p);
		try {
			if ((std::abs(kw.getPrawyGorny().getX() + 3.0) < epsilon) &&
				std::abs(kw.getPrawyGorny().getY() + 2.0) < epsilon) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...){
			std::cout << "INTERRUPTED!\n";
		}
	}
	void test_konwersja_punkt_kwadrat_2() {
		Punkt p(-5.5, 4.3);
		try {
			Kwadrat kw(p);
			if ((std::abs(kw.getPrawyGorny().getX() + 4.3) < epsilon) &&
				std::abs(kw.getPrawyGorny().getY() - 5.5) < epsilon) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}

	void test_konwersja_wektor_punkt_1() {
		Wektor w(2.0, 3.0);
		Punkt p(1.0, 1.0);
		try {
			p.zWektora(w, 3);
			if (std::abs(p.getX() - 6.0) < epsilon && 
				std::abs(p.getY() - 9.0) < epsilon) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	void test_konwersja_wektor_punkt_2() {
		Wektor w(2.5, -4.0);
		Punkt p(0.0, 0.0);
		try {
			p.zWektora(w, 3);
			if (std::abs(p.getX() - 7.5) < epsilon &&
				std::abs(p.getY() + 12.0) < epsilon) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	void test_konwersja_wektor_punkt_3() {
		Wektor w(1.0, 0.0);
		Punkt p(1.0, 1.0);
		try {
			p = Wektor::doPunktu(w, 5);
			if (std::abs(p.getX() - 5.0) < epsilon &&
				std::abs(p.getY() - 0.0) < epsilon) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	void test_konwersja_wektor_punkt_4() {
		Wektor w(2.5, -4.0);
		Punkt p(0.0, 0.0);
		try {
			p.zWektora(w);
			if (std::abs(p.getX() - 2.5) < epsilon &&
				std::abs(p.getY() + 4.0) < epsilon) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}

	void test_operator_przyrownania_kwadrat_1() {
		Punkt p1(1.0, 2.0);
		Punkt p2(2.0, 1.0);
		Punkt p3(3.0, 3.0);
		Punkt p4(-3.0, -3.0);
		Kwadrat kw1(p1, p2);
		Kwadrat kw2(p3, p4);
		try {
			
			if (!(kw1 == kw2)) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	void test_operator_przyrownania_kwadrat_2() {
		Punkt p1(1.0, 2.0);
		Punkt p2(2.0, 1.0);
		Punkt p3(5.0, 5.0);
		Punkt p4(4.0, 4.0);
		Kwadrat kw1(p1, p2);
		Kwadrat kw2(p3, p4);
		try {

			if (kw1 == kw2) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	void test_operator_dodawania_punkt_wektor_1() {
		Punkt p(3.2, 5.7);
		Wektor w(2.8, 0.3);
		try {
			if(std::abs((p + w).getX() - 6.0) < epsilon &&
			   std::abs((p+w).getY() - 6.0) < epsilon ) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...){
			std::cout << "INTERRUPTED!\n";
		}
	}
	void test_operator_dodawania_punkt_wektor_2() {
		Punkt p(3.2, 5.7);
		Wektor w(-1.8, -3.5);
		try {
			if (std::abs((p + w).getX() - 1.4) < epsilon &&
				std::abs((p + w).getY() - 2.2) < epsilon) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}

	void test_konwersji_kwadrat_wektor_1() {
		Kwadrat kw({ 2.0, 2.0 }, { 4.0, 4.0 });
		try {
			Wektor w(kw);
			if (std::abs(w.dlugosc() - 2 * std::sqrt(2)) < epsilon)
				std::cout << "OK!\n";
			else std::cout << "FAIL!\n";

		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	void test_konwersji_kwadrat_wektor_2() {
		Kwadrat kw({ 2.0, 2.0 }, { 6.0, 6.0 });
		try {
			Wektor w(kw);
			if (std::abs(w.dlugosc() - 4 * std::sqrt(2)) < epsilon)
				std::cout << "OK!\n";
			else std::cout << "FAIL!\n";

		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}

	void test_konwersji_punkty_wektor_1() {
		Punkt p1(1.0, 2.0);
		Punkt p2(4.0, 2.0);
		try {
			Wektor w = Wektor::zPunktow(p1, p2);
			if (std::abs(w.getDX() - 1) < epsilon &&
				std::abs(w.getDY()) < epsilon &&
				std::abs(w.dlugosc() - 1) < epsilon) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	void test_konwersji_punkty_wektor_2() {
		Punkt p1(2.0, 3.0);
		Punkt p2(5.0, 7.0);
		try {
			Wektor w = Wektor::zPunktow(p1, p2);
			if (std::abs(w.getDX() - 0.6) < epsilon &&
				std::abs(w.getDY() - 0.8) < epsilon &&
				std::abs(w.dlugosc() - 1) < epsilon) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}

	void uruchom_wszystkie_testy() {
		test_konwersja_punkt_kwadrat_1();
		test_konwersja_punkt_kwadrat_2();
		test_konwersja_wektor_punkt_1();
		test_konwersja_wektor_punkt_2();
		test_konwersja_wektor_punkt_3();
		test_konwersja_wektor_punkt_4();
		test_operator_przyrownania_kwadrat_1();
		test_operator_przyrownania_kwadrat_2();
		test_operator_dodawania_punkt_wektor_1();
		test_operator_dodawania_punkt_wektor_2();
		test_konwersji_kwadrat_wektor_1();
		test_konwersji_kwadrat_wektor_2();
		test_konwersji_punkty_wektor_1();
		test_konwersji_punkty_wektor_2();
	}
};

int main() {
	testy t;
	t.uruchom_wszystkie_testy();
}

#endif