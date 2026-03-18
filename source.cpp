#include <iostream>
#include <string>

using namespace std;

class OfficeComponent
{
protected:
  string name;
  double price;

public:
  OfficeComponent(string n, double p = 0.0)
  {
    name = n;
    price = p;
  }
  virtual ~OfficeComponent() {}
  virtual void add(OfficeComponent *component) {}
  virtual void remove(OfficeComponent *component) {}
  virtual double getPrice() = 0;
  virtual void print(int indent = 0) = 0;
};

class OfficeItem : public OfficeComponent
{
public:
  OfficeItem(string n, double p) : OfficeComponent(n, p) {}

  double getPrice() override
  {
    return price;
  }

  void print(int indent = 0) override
  {
    for (int i = 0; i < indent; i++)
    {
      cout << "  ";
    }
    cout << "- " << name << " ($" << price << ")\n";
  }
};

class OfficeComposite : public OfficeComponent
{
protected:
  OfficeComponent **children;
  int capacity;
  int count;

  void resize()
  {
    capacity *= 2;
    OfficeComponent **newChildren = new OfficeComponent *[capacity];
    for (int i = 0; i < count; i++)
    {
      newChildren[i] = children[i];
    }
    delete[] children;
    children = newChildren;
  }

public:
  OfficeComposite(string n, double p = 0.0) : OfficeComponent(n, p)
  {
    capacity = 2;
    count = 0;
    children = new OfficeComponent *[capacity];
  }

  ~OfficeComposite() override
  {
    for (int i = 0; i < count; i++)
    {
      delete children[i];
    }
    delete[] children;
  }

  void add(OfficeComponent *component) override
  {
    if (count == capacity)
    {
      resize();
    }
    children[count] = component;
    count++;
  }

  void remove(OfficeComponent *component) override
  {
    int index = -1;
    for (int i = 0; i < count; i++)
    {
      if (children[i] == component)
      {
        index = i;
        break;
      }
    }
    if (index != -1)
    {
      delete children[index];
      for (int i = index; i < count - 1; i++)
      {
        children[i] = children[i + 1];
      }
      count--;
    }
  }

  double getPrice() override
  {
    double total = price;
    for (int i = 0; i < count; i++)
    {
      total += children[i]->getPrice();
    }
    return total;
  }

  void print(int indent = 0) override
  {
    for (int i = 0; i < indent; i++)
    {
      cout << "  ";
    }
    cout << "+ " << name;
    if (price > 0)
    {
      cout << " ($" << price << ")";
    }
    cout << "\n";

    for (int i = 0; i < count; i++)
    {
      children[i]->print(indent + 1);
    }
  }
};

class Reception : public OfficeComposite
{
public:
  Reception(string n) : OfficeComposite(n) {}
};

class Classroom : public OfficeComposite
{
public:
  Classroom(string n) : OfficeComposite(n) {}
};

class Canteen : public OfficeComposite
{
public:
  Canteen(string n) : OfficeComposite(n) {}
};

int main()
{
  OfficeComposite *office = new OfficeComposite("Office Arrangement Plan");

  Reception *reception = new Reception("1. Reception");
  reception->add(new OfficeItem("a. Warm color theme", 1500));

  OfficeComposite *coffeeTable = new OfficeComposite("b. Coffee table", 500);
  coffeeTable->add(new OfficeItem("i. 15 'Computer World' magazines", 150));
  reception->add(coffeeTable);

  reception->add(new OfficeItem("c. Soft sofa", 3000));

  OfficeComposite *secDesk = new OfficeComposite("d. Secretary desk", 1200);
  OfficeComposite *secPC = new OfficeComposite("i. Computer", 2000);
  secPC->add(new OfficeItem("1. High capacity HDD", 400));
  secDesk->add(secPC);
  secDesk->add(new OfficeItem("ii. Office stationary kit", 250));
  reception->add(secDesk);

  reception->add(new OfficeItem("e. Water cooler", 800));

  Classroom *aud1 = new Classroom("2. Classroom 1");
  aud1->add(new OfficeItem("a. 10 desks", 5000));
  aud1->add(new OfficeItem("b. Board", 600));
  OfficeComposite *teachDesk1 = new OfficeComposite("c. Teacher's desk", 900);
  teachDesk1->add(new OfficeItem("i. Computer", 2000));
  aud1->add(teachDesk1);
  aud1->add(new OfficeItem("d. Math posters", 100));
  Classroom *aud2 = new Classroom("3. Classroom 2");
  OfficeComposite *desks2 = new OfficeComposite("a. 20 desks", 10000);
  desks2->add(new OfficeItem("i. Black color", 0));
  desks2->add(new OfficeItem("ii. Oval arrangement", 0));
  aud2->add(desks2);
  aud2->add(new OfficeItem("b. Board", 600));
  aud2->add(new OfficeItem("c. Soft sofa", 3000));
  Classroom *compAud = new Classroom("4. Computer Lab");
  OfficeComposite *pcStations = new OfficeComposite("a. 10 computer stations", 2000);
  OfficeComposite *stationPC = new OfficeComposite("i. Computer set", 25000);
  stationPC->add(new OfficeItem("1. CPU 2.2GHz", 0));
  stationPC->add(new OfficeItem("2. HDD 80GB", 0));
  stationPC->add(new OfficeItem("3. RAM 1024MB", 0));
  pcStations->add(stationPC);
  pcStations->add(new OfficeItem("ii. Power sockets", 500));
  compAud->add(pcStations);
  OfficeComposite *compBoard = new OfficeComposite("b. Board", 600);
  compBoard->add(new OfficeItem("i. Marker set", 50));
  compAud->add(compBoard);
  Canteen *canteen = new Canteen("5. Canteen");
  canteen->add(new OfficeItem("a. Coffee machine", 4000));
  OfficeComposite *lunchTable = new OfficeComposite("b. Table set", 300);
  lunchTable->add(new OfficeItem("i. 4 chairs", 800));
  canteen->add(lunchTable);
  canteen->add(new OfficeItem("c. Refrigerator", 1200));
  canteen->add(new OfficeItem("d. Sink", 500));
  office->add(reception);
  office->add(aud1);
  office->add(aud2);
  office->add(compAud);
  office->add(canteen);
  office->print();
  cout << "--------------------------------------" << endl;
  cout << "TOTAL PROJECT COST: $" << office->getPrice() << endl;

  delete office;
}