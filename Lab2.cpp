#include "Wybor.h"

using namespace std;

/*
* Uwaga: Zadania kod rozwiazania zaania umieszczaæ pomiêdzy #ifdef a #endif.
*/

#ifdef Zad_2_1

#include <cstring>

class Koder
{
	char* m_klucz = nullptr;
	int m_size = 0;
public:
	friend class testy;
	Koder() = delete;
	Koder(const char* i_klucz) { 
		setKlucz(i_klucz);
	}
	//kopia
	Koder(const Koder& k) {
		this->setKlucz(k.m_klucz);
	}
	Koder& operator=(const Koder& k) {
		this->setKlucz(k.m_klucz);
		return *this;
	}
	//przenoszenie
	Koder(Koder&& k)
		: m_klucz(k.m_klucz), m_size(k.m_size)
	{
		k.m_klucz = nullptr;
		k.m_size = 0;
	}
	Koder& operator=(Koder&& k) {
		m_klucz = k.m_klucz;
		m_size = k.m_size;
		k.m_klucz = nullptr;
		k.m_size = 0;
		return *this;
	}
	~Koder() {
		delete[] m_klucz;
	}
	void setKlucz(const char* i_klucz) {
		if (i_klucz == nullptr) return;
		int new_size = std::strlen(i_klucz) + 1;
		delete[] m_klucz;
		m_klucz = new char[new_size];
		strncpy(m_klucz, i_klucz, new_size);
		m_size = new_size - 1;
	}
	bool jestOK() {
		if (m_klucz == nullptr) throw (std::exception)("klucz nie istnieje!\n");
		return true;
	}
	void szyfruj(char* i_info, size_t i_liczZnak) const
	{
		if (i_info != nullptr && i_liczZnak > 0)
			for (size_t i = 0; i < i_liczZnak; i++)
				i_info[i] ^= m_klucz[i % m_size];
	}
	void deszyfruj(char* i_info, size_t i_liczZnak) const
	{
		szyfruj(i_info, i_liczZnak);
	}
};

class testy {
public:
	void test_operator_rowna_sie_kopia() {
		Koder k("pksem3");
		try {
			Koder b = k;
			if (k.jestOK() && b.jestOK()&& !std::strcmp(b.m_klucz, k.m_klucz)) {
				std::cout << "OK!\n";
			}
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	void test_konstruktor_kopiujacy() {
		Koder k("Lab_2_1");
		try {
			Koder b(k);
			if (b.jestOK() && k.jestOK() && !std::strcmp(b.m_klucz, k.m_klucz)) {
				std::cout << "OK!\n";
			}
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	void test_operator_rowna_sie_przenoszenie() {
		Koder k("error_404");
		try {
			char* wartosc = k.m_klucz;
			Koder b = std::move(k);
			if (b.jestOK() && !std::strcmp(b.m_klucz, wartosc)) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	void test_konstruktor_przenoszacy() {
		Koder k("IPPP");
		try {
			char* wartosc = k.m_klucz;
			Koder b(std::move(k));
			if (b.jestOK() && !std::strcmp(b.m_klucz, wartosc)) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	void uruchom_wszystkie_testy() {
		test_konstruktor_kopiujacy();
		test_konstruktor_przenoszacy();
		test_operator_rowna_sie_kopia();
		test_operator_rowna_sie_przenoszenie();
	}
};

int main()
{
	testy t;
	t.uruchom_wszystkie_testy();
}

#endif

#ifdef Zad_2_2

#include <vector>

class Koder
{
	char* m_klucz = nullptr;
	int m_size = 0;
	static int m_licznik_instancji;
	bool czyPodanoPrawidlowyKlucz(const char* i_klucz) {
		if (i_klucz == nullptr || std::strcmp(i_klucz, "") == 0) return false;
		return true;
	}
public:
	friend class testy;
	Koder() = delete;
	Koder(const char* i_klucz) {
		if (!czyPodanoPrawidlowyKlucz(i_klucz)) {
			delete this;
			return;
		}
		setKlucz(i_klucz);
		m_licznik_instancji++;
	}
	//kopia
	Koder(const Koder& k) {
		this->setKlucz(k.m_klucz);
		m_licznik_instancji++;
	}
	Koder& operator=(const Koder& k) {
		this->setKlucz(k.m_klucz);
		return *this;
	}
	//przenoszenie
	Koder(Koder&& k)
		: m_klucz(k.m_klucz), m_size(k.m_size)
	{
		k.m_klucz = nullptr;
		k.m_size = 0;
		m_licznik_instancji++;
	}
	Koder& operator=(Koder&& k) {
		m_klucz = k.m_klucz;
		m_size = k.m_size;
		k.m_klucz = nullptr;
		k.m_size = 0;
		return *this;
	}
	~Koder() {
		m_licznik_instancji--;
		delete[] m_klucz;
	}
	void setKlucz(const char* i_klucz) {
		if (!czyPodanoPrawidlowyKlucz(i_klucz)) return;
		if (i_klucz == nullptr) return;
		int new_size = std::strlen(i_klucz) + 1;
		if (m_klucz == nullptr) m_klucz = new char[new_size];
		else if (std::strlen(i_klucz) != std::strlen(m_klucz)) {
			delete[] m_klucz;
			m_klucz = new char[new_size];
		}
		strncpy(m_klucz, i_klucz, new_size);
		m_size = new_size - 1;
	}
	bool jestOK() {
		if (m_klucz == nullptr) throw (std::exception)("klucz nie istnieje!\n");
		return true;
	}
	void szyfruj(char* i_info, size_t i_liczZnak) const
	{
		if (i_info != nullptr && i_liczZnak > 0)
			for (size_t i = 0; i < i_liczZnak; i++)
				i_info[i] ^= m_klucz[i % m_size];
	}
	void deszyfruj(char* i_info, size_t i_liczZnak) const
	{
		szyfruj(i_info, i_liczZnak);
	}
};
int Koder::m_licznik_instancji = 0;

class testy {
private:
	using wsk_na_testy = void (testy::*)();
	std::vector<wsk_na_testy> tab_testow = { &testy::test_zmiana_klucza, &testy::test_dzialanie_kopii_glebokiej,
		                                     &testy::test_dzialanie_licznika_instancji_przenoszenie,
	                                         &testy::test_dzialanie_licznika_instancji_kopia,
		                                     &testy::test_dzialanie_licznika_instancji_usuowanie
	};
public:
	void test_zmiana_klucza() {
		Koder k("zlywynik");
		try {
			k.setKlucz("dobrywynik");
			if (k.jestOK() && !std::strcmp(k.m_klucz, "dobrywynik")) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	void test_dzialanie_kopii_glebokiej() {
		Koder k("zlywynik");
		try {
			Koder b(k);
			b.setKlucz("dobrywynik");
			if (k.jestOK() && !std::strcmp(k.m_klucz, "zlywynik")) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	void test_dzialanie_licznika_instancji_kopia() {
		int licznik_przed = Koder::m_licznik_instancji;
		Koder k1("123");
		try {
			Koder k2(k1);
			if (Koder::m_licznik_instancji - 2 == licznik_przed) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	void test_dzialanie_licznika_instancji_przenoszenie() {
		int licznik_przed = Koder::m_licznik_instancji;
		Koder k1("123");
		try {
			Koder k2(std::move(k1));
			Koder k3(std::move(k2));
			if (Koder::m_licznik_instancji - 3 == licznik_przed) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	void test_dzialanie_licznika_instancji_usuowanie() {
		int licznik_przed = Koder::m_licznik_instancji;
		Koder k1("123");
		try {
			{
				Koder k2(std::move(k1));
				Koder k3(std::move(k2));
			}
			if (Koder::m_licznik_instancji - 1 == licznik_przed) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	void uruchom_wszystkie_testy() {
		std::srand(std::time(0));
		for (int i = tab_testow.size() - 1; i >= 0; i--) {
			int random_number = std::rand() % (i + 1);
			std::swap(tab_testow[random_number], tab_testow[i]);
			(this->*tab_testow[i])();
		}
	}
};

int main()
{
	testy t;
	t.uruchom_wszystkie_testy();
}

#endif

#ifdef Zad_2_3

#include <vector>

class Koder
{
	//testy 
	using wsk_na_testy = void (*)();
	static std::vector<wsk_na_testy> tab_testow;
	//!testy
	char* m_klucz = nullptr;
	int m_size = 0;
	int miejsce_w_tablicy;
	static int m_licznik_instancji;
	static Koder** tab_koderow;
	static int rozmiar_tablicy;
	bool czyPodanoPrawidlowyKlucz(const char* i_klucz) {
		if (i_klucz == nullptr || std::strcmp(i_klucz, "") == 0) return false;
		return true;
	}
	Koder** alokujWiekszaPamiec() {
		Koder::rozmiar_tablicy *= 10;
		Koder** temp = new Koder*[Koder::rozmiar_tablicy];
		for (int i = 0; i < Koder::rozmiar_tablicy / 10; i++) {
			temp[i] = tab_koderow[i];
		}
		delete[] tab_koderow;
		delete tab_koderow;
		return temp;
	}
	void zwiekszInstancje(Koder* k) {
		miejsce_w_tablicy = m_licznik_instancji;
		m_licznik_instancji++;
		if (m_licznik_instancji > rozmiar_tablicy) {
			tab_koderow = alokujWiekszaPamiec();
		}
		Koder::tab_koderow[m_licznik_instancji - 1] = this;
	}
	void zmniejszInstancje(Koder* k) {
		m_licznik_instancji--; 
		std::swap(tab_koderow[k->miejsce_w_tablicy], tab_koderow[m_licznik_instancji]);
		delete tab_koderow[m_licznik_instancji];
		tab_koderow[m_licznik_instancji];
	}
public:
	static void uruchom_wszystkie_testy() {
		std::srand(std::time(0));
		for (int i = Koder::tab_testow.size() - 1; i >= 0; i--) {
			int random_number = std::rand() % (i + 1);
			std::swap(Koder::tab_testow[random_number], Koder::tab_testow[i]);
			(Koder::tab_testow[i])();
		}
	}
	Koder() = delete;
	Koder(const char* i_klucz) {
		if (!czyPodanoPrawidlowyKlucz(i_klucz)) {
			delete this;
			return;
		}
		setKlucz(i_klucz);
		zwiekszInstancje(this);
	}
	//kopia
	Koder(const Koder& k) {
		this->setKlucz(k.m_klucz);
		zwiekszInstancje(this);
	}
	Koder& operator=(const Koder& k) {
		this->setKlucz(k.m_klucz);
		return *this;
	}
	//przenoszenie
	Koder(Koder&& k)
		: m_klucz(k.m_klucz), m_size(k.m_size)
	{
		k.m_klucz = nullptr;
		k.m_size = 0;
		zwiekszInstancje(this);
	}
	Koder& operator=(Koder&& k) {
		m_klucz = k.m_klucz;
		m_size = k.m_size;
		k.m_klucz = nullptr;
		k.m_size = 0;
		return *this;
	}
	~Koder() {
		m_licznik_instancji--;
		delete[] m_klucz;
	}
	void setKlucz(const char* i_klucz) {
		if (!czyPodanoPrawidlowyKlucz(i_klucz)) return;
		if (i_klucz == nullptr) return;
		int new_size = std::strlen(i_klucz) + 1;
		if (m_klucz == nullptr) m_klucz = new char[new_size];
		else if (std::strlen(i_klucz) != std::strlen(m_klucz)) {
			delete[] m_klucz;
			m_klucz = new char[new_size];
		}
		strncpy(m_klucz, i_klucz, new_size);
		m_size = new_size - 1;
	}
	int zliczInstancjeOTymSamymKluczu() {
		int licznik = 0;
		for (int i = 0; i < Koder::m_licznik_instancji; i++) {
			if (!std::strcmp(tab_koderow[i]->m_klucz, this->m_klucz)) licznik++;
		}
		return --licznik; // zliczy tez instancje na ktorej sprawdzamy a lepiej zdekrementowac licznik niz sprawdzac kazda instancje
	}
	bool jestOK() {
		if (m_klucz == nullptr) throw (std::exception)("klucz nie istnieje!\n");
		return true;
	}
	void szyfruj(char* i_info, size_t i_liczZnak) const
	{
		if (i_info != nullptr && i_liczZnak > 0)
			for (size_t i = 0; i < i_liczZnak; i++)
				i_info[i] ^= m_klucz[i % m_size];
	}
	void deszyfruj(char* i_info, size_t i_liczZnak) const
	{
		szyfruj(i_info, i_liczZnak);
	}
private:
	//testy
	static void test_zmiana_klucza() {
		Koder k("zlywynik");
		try {
			k.setKlucz("dobrywynik");
			if (k.jestOK() && !std::strcmp(k.m_klucz, "dobrywynik")) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	static void test_dzialanie_kopii_glebokiej() {
		Koder k("zlywynik");
		try {
			Koder b(k);
			b.setKlucz("dobrywynik");
			if (k.jestOK() && !std::strcmp(k.m_klucz, "zlywynik")) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	static void test_dzialanie_licznika_instancji_kopia() {
		int licznik_przed = Koder::m_licznik_instancji;
		Koder k1("123");
		try {
			Koder k2(k1);
			if (Koder::m_licznik_instancji - 2 == licznik_przed) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	static void test_dzialanie_licznika_instancji_przenoszenie() {
		int licznik_przed = Koder::m_licznik_instancji;
		Koder k1("123");
		try {
			Koder k2(std::move(k1));
			Koder k3(std::move(k2));
			if (Koder::m_licznik_instancji - 3 == licznik_przed) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	static void test_dzialanie_licznika_instancji_usuowanie() {
		int licznik_przed = Koder::m_licznik_instancji;
		Koder k1("123");
		try {
			{
				Koder k2(std::move(k1));
				Koder k3(std::move(k2));
			}
			if (Koder::m_licznik_instancji - 1 == licznik_przed) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	static void test_zliczanie_instancji() {
		int stary_licznik = Koder::m_licznik_instancji;
		try {
			Koder k("1234");
			Koder b("5634");
			b = k;
			Koder c(k);
			if (Koder::m_licznik_instancji - 3 == stary_licznik) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	static void test_usuwanie_instancji() {
		try {
			int stary_licznik;
			{
				Koder k("1234");
				Koder b("5634");
				stary_licznik = Koder::m_licznik_instancji;
			}
			if (Koder::m_licznik_instancji + 2 == stary_licznik) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	static void test_zliczania_instancji_z_tym_samym_kluczem() {
		Koder a("123");
		Koder b("123");
		Koder c("456");
		Koder d("123");
		Koder e("1234");
		Koder f("123");
		try {
			if (a.zliczInstancjeOTymSamymKluczu() == 3) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	//zad 2_4 =====================================================
	static void test_zwalniania_pamieci(){
		std::cout << "Test zwalniania pamieci:\n";
		char** wsk;
		try {
			{
				Koder a("123");
				wsk = &a.m_klucz;
				if (std::strcmp(*wsk, "123") != 0) {
					std::cout << "FAIL!\n";
					return;
				}
			}
			if (std::strcmp(*wsk, "123")) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
			// wydaje mi sie ze moj kompilator nie ustawia specjalnych adresow dla zdealokowanej pamieci 
			// sprawdzilem to na milion sposobow sprawdzajac adresy roznych wskaznikow i wskaznik 2 stopnia 
			// wskazuje na adres wskaznika 1 stopnia a mimo to po usunieciu pamieci z tamtad ten adres sie nie zmienia
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
};
int Koder::m_licznik_instancji = 0;
int Koder::rozmiar_tablicy = 10;
Koder** Koder::tab_koderow = new Koder*[Koder::rozmiar_tablicy];
using wsk_na_testy = void (*)();
std::vector<wsk_na_testy> Koder::tab_testow = { &Koder::test_zmiana_klucza,
                                                &Koder::test_dzialanie_kopii_glebokiej,
											    &Koder::test_dzialanie_licznika_instancji_przenoszenie,
											    &Koder::test_dzialanie_licznika_instancji_kopia,
											    &Koder::test_dzialanie_licznika_instancji_usuowanie,
											    &Koder::test_zliczanie_instancji,
											    &Koder::test_usuwanie_instancji,
											    &Koder::test_zliczania_instancji_z_tym_samym_kluczem,
                                                &Koder::test_zwalniania_pamieci
};

int main()
{
	Koder::uruchom_wszystkie_testy();
}

#endif

#ifdef Zad_2_4

//zadanie 2_4 zostalo wykonane w Zad_2_3 i tutaj jest copy-on-write

#include <vector>
#include <cstring>
#include <stdexcept>

class Koder {
private:
	char* m_klucz = nullptr;
	int m_size = 0;
	int* m_licznik_dowiazan = nullptr;

	int miejsce_w_tablicy;
	static int m_licznik_instancji;
	static Koder** tab_koderow;
	static int rozmiar_tablicy;

	bool czyPodanoPrawidlowyKlucz(const char* i_klucz) {
		return i_klucz != nullptr && std::strcmp(i_klucz, "") != 0;
	}

	Koder** alokujWiekszaPamiec() {
		Koder::rozmiar_tablicy *= 10;
		Koder** temp = new Koder * [Koder::rozmiar_tablicy];
		for (int i = 0; i < Koder::rozmiar_tablicy / 10; i++) {
			temp[i] = tab_koderow[i];
		}
		delete[] tab_koderow;
		return temp;
	}
	void zwiekszInstancje(Koder* k) {
		miejsce_w_tablicy = m_licznik_instancji;
		m_licznik_instancji++;
		if (m_licznik_instancji > rozmiar_tablicy) {
			tab_koderow = alokujWiekszaPamiec();
		}
		Koder::tab_koderow[m_licznik_instancji - 1] = this;
	}
	void zmniejszInstancje(Koder* k) {
		m_licznik_instancji--;
		std::swap(tab_koderow[k->miejsce_w_tablicy], tab_koderow[m_licznik_instancji]);
		tab_koderow[m_licznik_instancji] = nullptr;
	}

	void copyOnWrite(Koder& k) {
		if (k.m_licznik_dowiazan != nullptr) {
			if (this->m_licznik_dowiazan != nullptr) kopiaGleboka();
			this->m_licznik_dowiazan = k.m_licznik_dowiazan;
			(*k.m_licznik_dowiazan)++;
		}
		else {
			k.m_licznik_dowiazan = new int(2);
			this->m_licznik_dowiazan = k.m_licznik_dowiazan;
		}
		kopiaPlytka(k);
	}

	void kopiaPlytka(Koder& k) {
		this->m_klucz = k.m_klucz;
		this->m_size = k.m_size;
	}

	void kopiaGleboka() {
		if (m_licznik_dowiazan != nullptr) {
			(*m_licznik_dowiazan)--;
			if (*m_licznik_dowiazan == 0) {
				delete[] m_klucz;
				m_klucz = nullptr;
				delete m_licznik_dowiazan;
			}
			m_licznik_dowiazan = nullptr;
		}
	}

	void wspoldzielKluczJezeliNieUnikalny(const char* i_klucz) {
		for (int i = 0; i < Koder::m_licznik_instancji; i++) {
			if (!tab_koderow[i] || tab_koderow[i] == this) continue;
			if (tab_koderow[i] && tab_koderow[i]->m_klucz != nullptr && std::strcmp(tab_koderow[i]->m_klucz, i_klucz) == 0) {
				copyOnWrite(*tab_koderow[i]);
				break;
			}
		}
	}

public:
	Koder() = delete;

	Koder(const char* i_klucz) {
		zwiekszInstancje(this);
		wspoldzielKluczJezeliNieUnikalny(i_klucz);
		if (!czyPodanoPrawidlowyKlucz(i_klucz))
			throw std::invalid_argument("podano nieprawidlowy klucz!");
		if (m_licznik_dowiazan == nullptr)
			setKlucz(i_klucz);
	}

	Koder(Koder& k) {
		zwiekszInstancje(&k);
		copyOnWrite(k);
	}

	Koder& operator=(Koder& k) {
		if (this == &k) return *this;
		copyOnWrite(k);
		return *this;
	}

	Koder(Koder&& k)
		: m_klucz(k.m_klucz), m_size(k.m_size), m_licznik_dowiazan(k.m_licznik_dowiazan) {
		zwiekszInstancje(&k);
		k.m_klucz = nullptr;
		k.m_size = 0;
		k.m_licznik_dowiazan = nullptr;
	}

	Koder& operator=(Koder&& k) {
		if (this != &k) {
			kopiaGleboka();
			m_klucz = k.m_klucz;
			m_size = k.m_size;
			m_licznik_dowiazan = k.m_licznik_dowiazan;

			k.m_klucz = nullptr;
			k.m_size = 0;
			k.m_licznik_dowiazan = nullptr;
		}
		return *this;
	}

	~Koder() {
		kopiaGleboka();
		zmniejszInstancje(this);
	}

	void setKlucz(const char* i_klucz) {
		if (!czyPodanoPrawidlowyKlucz(i_klucz)) return;
		if (m_licznik_dowiazan != nullptr)
			kopiaGleboka();
		else if (m_klucz != nullptr)
			delete[] m_klucz;

		wspoldzielKluczJezeliNieUnikalny(i_klucz);

		if (m_licznik_dowiazan == nullptr) {
			int new_size = std::strlen(i_klucz) + 1;
			m_klucz = new char[new_size];
			std::strncpy(m_klucz, i_klucz, new_size);
			m_size = new_size - 1;
		}
	}

	void szyfruj(char* i_info, size_t i_liczZnak) const {
		if (!i_info || i_liczZnak == 0) return;
		for (size_t i = 0; i < i_liczZnak; i++)
			i_info[i] ^= m_klucz[i % m_size];
	}

	void deszyfruj(char* i_info, size_t i_liczZnak) const {
		szyfruj(i_info, i_liczZnak);
	}

	int zliczInstancjeOTymSamymKluczu() {
		int licznik = 0;
		for (int i = 0; i < Koder::miejsce_w_tablicy; i++) {
			if (tab_koderow[i] && tab_koderow[i]->m_klucz && std::strcmp(tab_koderow[i]->m_klucz, m_klucz) == 0)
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
			if (a.m_klucz == b.m_klucz) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	static void test_wspoldzielenia_klucza_2() {
		try {
			Koder a("abcd");
			Koder b("33");
			b = a;
			if (a.m_klucz == b.m_klucz) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	static void test_licznika_dowiazan() {
		try {
			Koder a("abcd");
			Koder b(a);
			Koder c("aa");
			c = b;
			Koder d("abcd");
			if (b.m_licznik_dowiazan && *b.m_licznik_dowiazan == 4) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	static void test_zmiany_klucza_1() {
		try {
			Koder a("abcd");
			Koder b(a);
			b.setKlucz("333");
			if (std::strcmp(a.m_klucz, "abcd") == 0) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
	static void test_zmiany_klucza_2() {
		try {
			Koder a("abcd");
			Koder b("321");
			b = a;
			b.setKlucz("333");
			if (std::strcmp(a.m_klucz, "abcd") == 0) std::cout << "OK!\n";
			else std::cout << "FAIL!\n";
		}
		catch (...) {
			std::cout << "INTERRUPTED!\n";
		}
	}
};
int Koder::m_licznik_instancji = 0;
int Koder::rozmiar_tablicy = 10;
Koder** Koder::tab_koderow = new Koder * [Koder::rozmiar_tablicy ];


int main() {
	Koder::uruchom_wszystkie_testy();
}

#endif