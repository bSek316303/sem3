#include "Wybor.h"

using namespace std;

/*
* Uwaga: Zadania kod rozwiazania zaania umieszczaæ pomiêdzy #ifdef a #endif.
*/

#ifdef Zad_3_1
template<typename t, size_t size>
t mostFrequent(t (&data)[size], int& highestFreq)
{
	if (data != nullptr && size > 0)
	{
		highestFreq = 1;
		t mostFreq = data[0], freq = 0;
		for (int element = 0; element < size; element++)
		{
			freq = 0;
			for (int another = 0; another < size; another++)
				if (data[element] == data[another])
					freq++;
			if (freq > highestFreq)
			{
				highestFreq = freq;
				mostFreq = data[element];
	}
}
		return mostFreq;
	}
	else throw(std::domain_error("No data!"));
}

template<typename t, std::size_t size>
void add(t** adreses, t* adres)
{
	if (adreses != nullptr && size > 0)
	{
		t** firstEmpty = nullptr;
		for (t** adr = adreses; adr < adreses + size; adr++)
		{
			if (*adr == adres)
				throw std::domain_error("Adress already exist!");
			else if (*adr == nullptr && firstEmpty == nullptr)
				firstEmpty = adr;
		}
		if (firstEmpty != nullptr)
			*firstEmpty = adres;
	}
	else throw(std::domain_error("No data!"));
}

void test_dzialania_dla_double() {
	double tabDouble[] = { 2.1, 2.11, 2.335, 3.55342, 3.77, 1.2, 1.0, -1.3, 2.11, 2.11, 7.57, 4.52 };
	int wynik;
	double liczba = 2.11;
	try {
		std::cout << mostFrequent(tabDouble, wynik);
		std::cout << " " << wynik << '\n';
		if (mostFrequent(tabDouble, wynik) == 2.11 && wynik == 3) std::cout << "OK!\n";
		else std::cout << "FAIL!\n";
	}
	catch (...) {
		std::cout << "INTERRUPTED!\n";
	}
}
void test_dzialania_dla_char() {
	char tabChar[] = { 'a','b','a','b','a','b', 'c','d'};
	int wynik;
	try {
		if (mostFrequent(tabChar, wynik) == 'a' && wynik == 3) std::cout << "OK!\n";
		else std::cout << "FAIL!\n";
	}
	catch (...) {
		std::cout << "INTERRUPTED!\n";
	}
}
void test_dzialanie_add_dla_int() {
	int zm1 = 3;
	int zm2 = 4;
	int zm3 = 2;
	int* tabAdr[5] = { &zm1, &zm2 };
	try {
		add<int, 5>(tabAdr, &zm3);
		if (tabAdr[2] == &zm3) std::cout << "OK!\n";
		else std::cout << "FAIL!\n";
	}
	catch (...) {
		std::cout << "INTERRUPTED!\n";
	}
}

int main()
{
	// dla mostFrequent:
	int tabInt[] = { 1,2,3,4,4,5,6,8,8,8,1,4,1,2,5,8,5,5,1,8 };
	int wynik = 0;
	cout << mostFrequent(tabInt, wynik);
	cout << " (" << wynik << ")" << endl;

	// dla add:
	double zm1 = 1.0, zm2 = 2.0, zm3 = 3.0;
	cout << "Adresy zmiennych:\nzm1: " << &zm1
		<< " zm2: " << &zm2 << " zm3: " << &zm3 << endl;
	double* tabAdr[10] = { &zm1, &zm2 };
	cout << "Adresy w tab:\n";
	for (int i = 0; i < 10; i++)
		cout << "tabAdr[" << i << "]: " << tabAdr[i] << endl;

	try { add<double ,10>(tabAdr, &zm3); }
	catch (std::exception e) { cout << "zm3(1): " << e.what() << endl; }
	try { add<double, 10>(tabAdr, &zm1); }
	catch (std::exception e) { cout << "zm1(1): " << e.what() << endl; }
	try { add<double, 10>(tabAdr, &zm3); }
	catch (std::exception e) { cout << "zm3(2): " << e.what() << endl; }

	for (int i = 0; i < 10; i++)
		cout << "tabAdr[" << i << "]: " << tabAdr[i] << endl;
	test_dzialania_dla_double();
	test_dzialania_dla_char();
	test_dzialanie_add_dla_int();
}

#endif

#ifdef Zad_3_2

#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

template<typename t, unsigned int ROZMIAR>
class Urna
{
private:
	static bool s_genZainicjowany;
	t m_elementy[ROZMIAR];
	int m_wylosowane = 0;
	int m_liczEl = 0;

	static void test_konwersji_urna_urna_wiekszy_mniejszy () {
		int tab1 = { 0,1,2,3,4,5,6,7,8,9 };
		int tab2 = { 0,1,2,3,4 };
		Urna ur1<int, 10>(&tab1, 10);
		try {
			Urna ur2<int, 5>(ur1);
			for (int i = 0; i < 5; i++) {
				if (ur2.m_elementy[i] != i) {
					std::cout << "FAIL!\n";
					return;
				}
			}
			std::cout << "OK!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	static void test_porownanie_1() {

	}
	static void test_porownanie_2() {

	}


public:
	void uruchom_testy() {
		test_konwersji_urna_urna_wiekszy_mniejszy();

	}
	template<unsigned int N>
	Urna(const Urna<t, N>& ur);
	Urna(int* tab = nullptr, int size = 0)
	{
		if (!s_genZainicjowany)
		{
			srand(time(0));
			s_genZainicjowany = true;
		}
		setElementy(tab, size);
	}

	void wypiszZawartosc()
	{
		for (size_t el = 0; el < m_liczEl; el++)
			std::cout << m_elementy[el] << ' ';
	}
    
	void setElementy(t* tab, int size)
	{
		if (tab != nullptr && 0 < size)
		{
			m_liczEl = (ROZMIAR < size) ? ROZMIAR : size;
			memcpy(m_elementy, tab, m_liczEl * sizeof(t));
		}
	}

	t losujBezZwaracania()
	{
		int zakresLosowania = m_liczEl - m_wylosowane;
		if (0 < zakresLosowania)
		{
			int indeks = rand() % zakresLosowania;
			std::swap(m_elementy[indeks], m_elementy[zakresLosowania - 1]);
			m_wylosowane++;
			return m_elementy[--zakresLosowania];
		}
		else throw std::domain_error("Brak elementow");
	}

	void reset()
	{
		m_wylosowane = 0;
	}

	int pozostaloDoWylosowania()
	{
		return m_liczEl - m_wylosowane;
	}
	friend bool operator==(const Urna<t, ROZMIAR>& lewy, const Urna<t, ROZMIAR>& prawy)
	{
		// Zasada porównania:
		// Ka¿dy element w "mniejszym" musi wystapiæ przynajmniej raz w "wiekszym" (decyduje liczba
		// aktualnie wykrzystywanych elementów).

		// Porównanie to¿samoœciowe powinno byæ wykonywane, gdy parametry realizacji szablonu mog¹ byæ identyczne:
		if (&lewy == &prawy)
			return true;
		else
		{
			Urna mniejszy = (lewy.m_liczEl < prawy.m_liczEl) ? lewy : prawy;
			Urna wiekszy = (lewy.m_liczEl < prawy.m_liczEl) ? prawy : lewy;

			bool zawieraSie = true, jest = true;
			// Pêtla wykonuje siê dla ka¿dego elementu z "mniejszego"
			// ale tylko jeœli te juz sparwdzone wystapi³y w "wiekszym".
			// Pierwszy element, ktory nie zostanie znaleziony ustawia
			// obie flagi ("jest" i "zawieraSie" na "false") co przek³ada
			// siê na przerwanie zewnêtrznej petli. Tylko jesli wszytkie
			// elementy "mniejszgo" odnajd¹ sie w "wiekszym" faga
			// "zawieraSie" zostanie utrzymana w stanie "true".
			for (int l = 0; l <= mniejszy.m_liczEl && zawieraSie; l++)
			{
				jest = false;
				for (int p = 0; p <= wiekszy.m_liczEl; p++)
					if (lewy.m_elementy[l] == prawy.m_elementy[p])
					{
						jest = true;
						break;
					}
				zawieraSie = jest;
			}
			return zawieraSie;
		}
	}
};

template<typename t, unsigned int ROZMIAR>
bool Urna<t, ROZMIAR>::s_genZainicjowany = false;

template<typename t, unsigned int M>
template<unsigned int N>
Urna<t, M>::Urna(const Urna<t, N>& ur) {
	//nie sprawdzam s_genzainicjalizowany poniewaz skoro biore dane z innej instancji to ona juz go zainicjalizowala
	srand(time(0));
	int mniejszy = (M < N) ? M : N;
	for (int i = 0; i < mniejszy; i++) {
		m_elementy[i] = ur.m_elementy[i];
	}
}

using namespace std;

int main()
{
	//Tworzenie instancji:
	int tab1[] = { 1,2,3,5 }; int n1 = sizeof(tab1) / sizeof(int);
	int tab2[] = { 1,2,3,5,6,7 }; int n2 = sizeof(tab2) / sizeof(int);
	int tab3[] = { 1,3,5,8,9,0,0 }; int n3 = sizeof(tab3) / sizeof(int);
	Urna<int, 4> ur1(tab1, n1), ur2(tab2, n2), ur3(tab3, n3);

	//Porownywanie przed losowaniem:
	cout << boolalpha << "Przed losowaniem:\n";
	cout << "Ur1 == Ur2: " << (ur1 == ur2) << endl;
	cout << "Ur1 == Ur3: " << (ur1 == ur3) << endl;
	cout << "Ur2 == Ur3: " << (ur2 == ur3) << endl;

	//Sparwdzenie losowania:
	cout << "Losowanie:\n";
	try
	{
		for (int i = 0; i < 100; i++)
		{
			cout << " Ur1: " << ur1.losujBezZwaracania() << endl;
			cout << " Ur2: " << ur2.losujBezZwaracania() << endl;
			cout << " Ur3: " << ur3.losujBezZwaracania() << endl;
		}
	}
	catch (std::exception& e)
	{
		cout << e.what() << " - Pozostalo: " << endl;
		cout << "Ur1: " << ur1.pozostaloDoWylosowania() << endl;
		cout << "Ur2: " << ur2.pozostaloDoWylosowania() << endl;
		cout << "Ur3: " << ur3.pozostaloDoWylosowania() << endl;
	}

	//Porownywanie po losowaniu:
	cout << "Po losowaniu:\n";
	cout << "Ur1 == Ur2: " << (ur1 == ur2) << endl;
	cout << "Ur1 == Ur3: " << (ur1 == ur3) << endl;
	cout << "Ur2 == Ur3: " << (ur2 == ur3) << endl;


}

#endif

#ifdef Zad_3_3

#include <vector>
#include <cstring>
#include <stdexcept>
#include <string>

class Koder {
private:
	std::shared_ptr<std::string> m_klucz = nullptr;

	int miejsce_w_tablicy;
	static int m_licznik_instancji;
	static std::vector<Koder*> tab_koderow;
	// nie moge zrobic tego na smart pointerach z tej racji ze smart pointer zaalokuje pamiec dynamiczna
	// a ten wektor sluzy do trzymania wskaznikow na instancje, a nie ich dynamicznych kopii

	bool czyPodanoPrawidlowyKlucz(const std::string& i_klucz) {
		return i_klucz != "";
	}

	void zwiekszInstancje() {
		miejsce_w_tablicy = m_licznik_instancji++;
		if (m_licznik_instancji >= tab_koderow.size()) tab_koderow.reserve(tab_koderow.size() * 10);
		tab_koderow.push_back(this);
	}

	void zmniejszInstancje() {
		m_licznik_instancji--;
		if (miejsce_w_tablicy != m_licznik_instancji) {
			std::swap(tab_koderow[miejsce_w_tablicy], tab_koderow[m_licznik_instancji]);
			tab_koderow[miejsce_w_tablicy]->miejsce_w_tablicy = miejsce_w_tablicy;
		}
		tab_koderow.pop_back();
	}

	int wspoldzielKluczJezeliNieUnikalny(const std::string& i_klucz) {
		for (const auto& k : tab_koderow) {
			if (!k || k == this) continue;
			if (k->m_klucz != nullptr && *k->m_klucz == i_klucz) {
				this->m_klucz = k->m_klucz;
				return 1;
			}
		}
		return 0;
	}

public:
	// ifdef debug pominiete z racji na labolatoryjny typ kodu
	static void wyswietlTabKoderow() {
		int i = 0;
		for (const auto& k : tab_koderow) {
			std::cout << "iteracja: " << i++ << " miejsce w tablicy: " << k->miejsce_w_tablicy << " klucz: " << *(k->m_klucz) << " w pamieci: " << k->m_klucz <<"\n";
		}
	}
	Koder() = delete;

	Koder(const std::string& i_klucz) {
		zwiekszInstancje();
		if (!czyPodanoPrawidlowyKlucz(i_klucz))
			throw std::invalid_argument("podano nieprawidlowy klucz!");
		setKlucz(i_klucz);
	}

	Koder(Koder& k) {
		zwiekszInstancje();
		m_klucz = k.m_klucz;
	}

	Koder& operator=(Koder& k) {
		if (this == &k) return *this;
		m_klucz = k.m_klucz;
		return *this;
	}

	Koder(Koder&& k)
		: m_klucz(k.m_klucz) {
		zwiekszInstancje();
		k.m_klucz = nullptr;
	}

	Koder& operator=(Koder&& k) {
		if (this == &k) return *this;
		m_klucz = k.m_klucz;
		k.m_klucz = nullptr;
		return *this;
	}

	~Koder() {
		zmniejszInstancje();
	}

	void setKlucz(const std::string& i_klucz) {
		if (!czyPodanoPrawidlowyKlucz(i_klucz)) return;
		if (!wspoldzielKluczJezeliNieUnikalny(i_klucz)) {
			m_klucz = std::make_shared<std::string>(i_klucz);
		}
	}

	void szyfruj(std::string& i_info) const {
		if (i_info == "") return;
		const size_t size = (*m_klucz).size();
		for (size_t i = 0; i < i_info.size(); i++)
			i_info[i] ^= (*m_klucz)[i % size];
	}

	void deszyfruj(std::string& i_info) const {
		szyfruj(i_info);
	}

	int zliczInstancjeOTymSamymKluczu() {
		int licznik = 0;
		for (const auto& k : tab_koderow) {
			if (k && k->m_klucz && *(this->m_klucz.get()) == *(k->m_klucz.get()))
				licznik++;
		}
		return licznik - 1;
	}

	bool jestOK() {
		if (!m_klucz)
			throw std::runtime_error("klucz nie istnieje!");
		return true;
	}
	static void uruchom_wszystkie_testy() {
		test_wspoldzielenia_klucza_1();
		test_wspoldzielenia_klucza_2();
		test_licznika_dowiazan();
		test_zmiany_klucza_1();
		test_zmiany_klucza_2();
	}
private:
	//testy 
	static void test_wspoldzielenia_klucza_1() {
		try {
			Koder a("abcd");
			Koder b(a);
			Koder::wyswietlTabKoderow();
			if (a.m_klucz == b.m_klucz) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	static void test_wspoldzielenia_klucza_2() {
		Koder::wyswietlTabKoderow();
		try {
			Koder a("abcd");
			Koder b("33");
			std::cout << "przed nadpisaniem:\n ";
			Koder::wyswietlTabKoderow();
			b = a;
			std::cout << "po nadpisaniu:\n ";
			Koder::wyswietlTabKoderow();
			if (a.m_klucz == b.m_klucz) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	static void test_licznika_dowiazan() {
		Koder::wyswietlTabKoderow();
		try {
			Koder a("abcd");
			Koder b(a);
			Koder c("aa");
			std::cout << "przed nadpisaniem:\n ";
			Koder::wyswietlTabKoderow();
			c = b;
			Koder d("abcd");
			std::cout << "po nadpisaniu:\n ";
			Koder::wyswietlTabKoderow();
			if (b.m_klucz.use_count() && b.m_klucz.use_count() == 4) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	static void test_zmiany_klucza_1() {
		Koder::wyswietlTabKoderow();
		try {
			Koder a("abcd");
			Koder b(a);
			std::cout << "1\n";
			b.setKlucz("333");
			std::cout << "2\n";
			if (*(a.m_klucz.get()) == "abcd") std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	static void test_zmiany_klucza_2() {
		Koder::wyswietlTabKoderow();
		try {
			Koder a("abcd");
			Koder b("321");
			b = a;
			b.setKlucz("333");
			if (*(a.m_klucz.get()) == "abcd") std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
};
int Koder::m_licznik_instancji = 0;
std::vector<Koder*> Koder::tab_koderow;

int main() {
	Koder::uruchom_wszystkie_testy();
}

#endif

#ifdef Zad_3_4

#include <array>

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
	{}
};
template<int m_Wym>
class Punkt {
	friend class testy;
	std::array<double, m_Wym> wymiary;
	void sprawdzCzyWymiarIstnieje(int wymiar) const {
		if (wymiar >= wymiary.size()) throw std::invalid_argument("wybrano wymiar ktorego ten punkt nie posiada!");
	}
public:
	void setWymiar(double wartosc, int wymiar) {
		sprawdzCzyWymiarIstnieje(wymiar);
		wymiary[wymiar] = wartosc;
	}
	template <size_t N>
	void setWymiary(const std::array<double, N>& wartosci) { 
		if (wartosci.size() == 0) return;
		for (size_t i = 0; i < N; i++) {
			setWymiar(wartosci[i], i);
		}
	}
	double getWymiar(int wymiar) const {
		sprawdzCzyWymiarIstnieje(wymiar);
		return wymiary[wymiar];
	}
	template <size_t N>
	std::array<double, N> getWymiary() const { 
		std::array<double, N> temp{};
		int minWymiar = (wymiary.size() < N) ? wymiary.size() : N;
		for (int i = 0; i < minWymiar; i++) {
			temp[i] = wymiary[i];
		}
		return temp;
	}
	Punkt() {
		wymiary.fill(0.0);
	}
	template<int N>
	Punkt(const std::array<double, N>& wartosci){
		setWymiary<N>(wartosci);
	}
	void przesunOWektor(const Wektor& w) {
		setXY(getWymiar(0) + w.getDX(), getWymiar(1) + w.getDY());
	}
	double obliczOdleglosc(const Punkt<m_Wym>& p) const {
		double suma = 0;
		for (int i = 0; i < m_Wym; i++) {
			 suma += (getWymiar(i) - p.getWymiar(i)) * (getWymiar(i) - p.getWymiar(i));
		}
		return std::sqrt(suma);
	}
	double obliczOdlegloscOdPoczatkuUkladu() const {
		double suma = 0.0;
		for (int i = 0; i < m_Wym; i++) {
			suma += (getWymiar(i) * getWymiar(i));
		}
		return std::sqrt(suma);
	}
	template<size_t N>
	Punkt& operator=(const Punkt<N>& p) {
		if (m_Wym == N) return *this;
		int minWymiar = m_Wym;
		if (m_Wym > N) { 
			wymiary.fill(0.0); 
			minWymiar = N;
		}
		for (int i = 0; i < minWymiar; i++) {
			setWymiar(p.getWymiar(i), i);
		}
		return *this;
	}
	template<size_t M>
	bool operator==(const Punkt<M>& p) const {
		int minWymiar = (m_Wym < M) ? m_Wym : M;
		for (size_t i = 0; i < minWymiar; ++i) {
			if (wymiary[i] != p.getWymiar(i))
				return false;
		}
		return true;
	}
	template<size_t M>
	bool operator!=(const Punkt<M>& p) {
		return !(*this == p);
	}
	template<size_t M>
	bool operator>(const Punkt<M>& p) {
		return (obliczOdlegloscOdPoczatkuUkladu() > p.obliczOdlegloscOdPoczatkuUkladu());
	}
	template<size_t M>
	bool operator<(const Punkt<M>& p) {
		return !(*this > p);
	}
	template<size_t M>
	bool operator>=(const Punkt<M>& p) {
		return (obliczOdleglosc({ 0.0, 0.0 }) >= p.obliczOdleglosc({ 0.0, 0.0 }));
	}
	template<size_t M>
	bool operator<=(const Punkt<M>& p) {
		return (obliczOdleglosc({ 0.0, 0.0 }) >= p.obliczOdleglosc({ 0.0, 0.0 }));
	}
};

class testy {
public:
	static void uruchom_wszystkie_testy() {
		test_operator_przyrownania();
		test_operator_kopiowania_1();
		test_operator_kopiowania_2();
	}
private:
	static void test_operator_przyrownania() {
		try {
			std::array<double, 4> a1 = { 3.0, 2.0, 1.0, 5.0 };
			std::array<double, 3> a2 = { 3.0, 2.0, 1.0 };
			Punkt<4> p1(a1);
			Punkt<3> p2(a2);
			if (p1 == p2) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (std::invalid_argument& e) {
			std::cout << e.what() << "\n";
		}
		catch (...) {
			std::cout << "INTERRPUTED!\n";
		}
	}
	static void test_operator_kopiowania_1() {
		try {
			std::array<double, 4> a1 = { 3.0, 2.0, 1.0, 5.0 };
			std::array<double, 3> a2 = { 3.0, 2.0, 1.0 };
			Punkt<4> p1(a1);
			Punkt<3> p2(a2);
			p1 = p2;
			if (p1 == p2 && p1.wymiary[3] == 0.0) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (std::invalid_argument& e) {
			std::cout << e.what() << "\n";
		}
		catch (...) {
			std::cout << "INTERRPUTED!\n";
		}
	}
	static void test_operator_kopiowania_2() {
		try {
			std::array<double, 4> a1 = { 3.0, 2.0, 1.0, 5.0 };
			std::array<double, 3> a2 = { 3.0, 2.0, 1.0 };
			Punkt<4> p1(a1);
			Punkt<3> p2(a2);
			p2 == p1;
			if (p1 == p2 && p2.wymiary.size() == 3) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (std::invalid_argument& e) {
			std::cout << e.what() << "\n";
		}
		catch (...) {
			std::cout << "INTERRPUTED!\n";
		}
	}
};

int main() {
	testy::uruchom_wszystkie_testy();
}

#endif