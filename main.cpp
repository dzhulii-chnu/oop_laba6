#include <iostream>
using namespace std;
#include <iostream>

using namespace std;

class A1 {
protected: int a1;
public:
    A1() : a1(1) {}
    A1(const A1& o) = default;
    virtual ~A1() {}
    friend ostream& operator<<(ostream& os, const A1& obj);
};

class A2 {
protected: int a2;
public:
    A2() : a2(2) {}
    A2(const A2& o) = default;
    virtual ~A2() {}
    friend ostream& operator<<(ostream& os, const A2& obj);
};

class B1 : public A1 {
protected: int b1;
public:
    B1() : A1(), b1(3) {}
    B1(const B1& o) = default;
    virtual ~B1() {}
    friend ostream& operator<<(ostream& os, const B1& obj);
};

class B2 : public A1, public A2 {
protected: int b2;
public:
    B2() : A1(), A2(), b2(4) {}
    B2(const B2& o) = default;
    virtual ~B2() {}
    friend ostream& operator<<(ostream& os, const B2& obj);
};

class B3 : public B2 {
protected: int b3;
public:
    B3() : B2(), b3(5) {}
    B3(const B3& o) = default;
    virtual ~B3() {}
    friend ostream& operator<<(ostream& os, const B3& obj);
};

class C : public B1, public B2, public B3 {
protected: int c;
public:
    C() : c(6) {}
    C(const C& o) = default;
    virtual ~C() {}
    friend ostream& operator<<(ostream& os, const C& obj);
};

ostream& operator<<(ostream& os, const A1& obj) { os << "A1 - " << obj.a1; return os; }
ostream& operator<<(ostream& os, const A2& obj) { os << "A2 - " << obj.a2; return os; }
ostream& operator<<(ostream& os, const B1& obj) { os << "B1 - " << obj.b1; return os; }
ostream& operator<<(ostream& os, const B2& obj) { os << "B2 - " << obj.b2; return os; }
ostream& operator<<(ostream& os, const B3& obj) { os << "B3 - " << obj.b3; return os; }
ostream& operator<<(ostream& os, const C& obj)  { os << "C - " << obj.c; return os; }

class A1_V {
protected: int a1;
public:
    A1_V() : a1(1) {}
    A1_V(const A1_V& o) = default;
    virtual ~A1_V() {}
    friend ostream& operator<<(ostream& os, const A1_V& obj);
};

class A2_V {
protected: int a2;
public:
    A2_V() : a2(2) {}
    A2_V(const A2_V& o) = default;
    virtual ~A2_V() {}
    friend ostream& operator<<(ostream& os, const A2_V& obj);
};

class B1_V : virtual public A1_V {
protected: int b1;
public:
    B1_V() : A1_V(), b1(3) {}
    B1_V(const B1_V& o) = default;
    virtual ~B1_V() {}
    friend ostream& operator<<(ostream& os, const B1_V& obj);
};

class B2_V : virtual public A1_V, virtual public A2_V {
protected: int b2;
public:
    B2_V() : A1_V(), A2_V(), b2(4) {}
    B2_V(const B2_V& o) = default;
    virtual ~B2_V() {}
    friend ostream& operator<<(ostream& os, const B2_V& obj);
};

class B3_V : virtual public B2_V {
protected: int b3;
public:
    B3_V() : B2_V(), b3(5) {}
    B3_V(const B3_V& o) = default;
    virtual ~B3_V() {}
    friend ostream& operator<<(ostream& os, const B3_V& obj);
};

class C_V : public B1_V, virtual public B2_V, public B3_V {
protected: int c;
public:
    C_V() : A1_V(), A2_V(), B2_V(), c(6) {}
    C_V(const C_V& o) = default;
    virtual ~C_V() {}
    friend ostream& operator<<(ostream& os, const C_V& obj);
};

ostream& operator<<(ostream& os, const A1_V& obj) { os << "A1_V - " << obj.a1; return os; }
ostream& operator<<(ostream& os, const A2_V& obj) { os << "A2_V - " << obj.a2; return os; }
ostream& operator<<(ostream& os, const B1_V& obj) { os << "B1_V - " << obj.b1; return os; }
ostream& operator<<(ostream& os, const B2_V& obj) { os << "B2_V - " << obj.b2; return os; }
ostream& operator<<(ostream& os, const B3_V& obj) { os << "B3_V - " << obj.b3; return os; }
ostream& operator<<(ostream& os, const C_V& obj)  { os << "C_V - " << obj.c; return os; }

void Task1() {
    C nonVirtualObj;
    C_V virtualObj;

    cout << nonVirtualObj << endl;
    cout << virtualObj << endl;

    C copyNV = nonVirtualObj;
    C_V copyV = virtualObj;
    cout << copyNV << endl;
    cout << copyV << endl;

    cout << "sizeof(C) - " << sizeof(nonVirtualObj) << endl;
    cout << "sizeof(C_V) - " << sizeof(virtualObj) << endl;


}
#include <iostream>
#include <cmath>

using namespace std;


class Curve {
public:
    Curve() {}
    Curve(const Curve& other) {}

    virtual ~Curve() {}


    virtual double calculateY(double x) const = 0;
};




class Line : public Curve {
protected:
    double a, b;
public:
    Line() : Curve(), a(1), b(0) {}
    Line(double a_val, double b_val) : Curve(), a(a_val), b(b_val) {}
    Line(const Line& other) : Curve(other), a(other.a), b(other.b) {}

    virtual ~Line() {}

    double calculateY(double x) const override {
        return a * x + b;
    }

    friend ostream& operator<<(ostream& os, const Line& l);
    friend istream& operator>>(istream& is, Line& l);
};



class Ellipse : public Curve {
protected:
    double a, b;
public:
    Ellipse() : Curve(), a(1), b(1) {}
    Ellipse(double a_val, double b_val) : Curve(), a(a_val), b(b_val) {}
    Ellipse(const Ellipse& other) : Curve(other), a(other.a), b(other.b) {}

    virtual ~Ellipse() {}

    double calculateY(double x) const override {
        double val = 1.0 - (x * x) / (a * a);
        return (val >= 0) ? b * sqrt(val) : 0;
    }

    friend ostream& operator<<(ostream& os, const Ellipse& e);
    friend istream& operator>>(istream& is, Ellipse& e);
};



class Hyperbola : public Curve {
protected:
    double a, b;
public:
    Hyperbola() : Curve(), a(1), b(1) {}
    Hyperbola(double a_val, double b_val) : Curve(), a(a_val), b(b_val) {}
    Hyperbola(const Hyperbola& other) : Curve(other), a(other.a), b(other.b) {}

    virtual ~Hyperbola() {}

    double calculateY(double x) const override {
        double val = (x * x) / (a * a) - 1.0;
        return (val >= 0) ? b * sqrt(val) : 0;
    }

    friend ostream& operator<<(ostream& os, const Hyperbola& h);
    friend istream& operator>>(istream& is, Hyperbola& h);
};


ostream& operator<<(ostream& os, const Line& l) {
    os << "Line - " << l.a << " " << l.b;
    return os;
}
istream& operator>>(istream& is, Line& l) {
    is >> l.a >> l.b;
    return is;
}

ostream& operator<<(ostream& os, const Ellipse& e) {
    os << "Ellipse - " << e.a << " " << e.b;
    return os;
}
istream& operator>>(istream& is, Ellipse& e) {
    is >> e.a >> e.b;
    return is;
}

ostream& operator<<(ostream& os, const Hyperbola& h) {
    os << "Hyperbola - " << h.a << " " << h.b;
    return os;
}
istream& operator>>(istream& is, Hyperbola& h) {
    is >> h.a >> h.b;
    return is;
}


void Task2() {
    double testX = 4.0;


    Line l(2.0, 3.0);
    Ellipse e(5.0, 3.0);
    Hyperbola h(2.0, 1.0);

    cout << l << " Y: " << l.calculateY(testX) << endl;
    cout << e << " Y: " << e.calculateY(testX) << endl;
    cout << h << " Y: " << h.calculateY(testX) << endl;

    cout<<"test const cop"<<endl;
    Line li1 = l;
    cout << li1 << endl;

    cout << "test user value " << endl;
    cout << "input a b: " << endl;
    Line userLine;
    cin >> userLine;
    cout << userLine << " Y: " << userLine.calculateY(testX) << endl;

}
#include <iostream>
#include <string>

using namespace std;


class File {
protected:
    string filename;
public:
    File() : filename("unknown.txt") {}
    File(const string& name) : filename(name) {}
    File(const File& other) : filename(other.filename) {}

    virtual ~File() {}

    string getFilename() const { return filename; }
};




class rFile : virtual public File {
protected:
    string data;
public:
    rFile() : File(), data("Empty") {}
    rFile(const string& name, const string& d) : File(name), data(d) {}
    rFile(const rFile& other) : File(other), data(other.data) {}

    virtual ~rFile() {}

    friend ostream& operator<<(ostream& os, const rFile& rf);
    friend istream& operator>>(istream& is, rFile& rf);
};

class wFile : virtual public File {
protected:
    string buffer;
public:
    wFile() : File(), buffer("") {}
    wFile(const string& name, const string& buf = "") : File(name), buffer(buf) {}
    wFile(const wFile& other) : File(other), buffer(other.buffer) {}

    virtual ~wFile() {}

    friend ostream& operator<<(ostream& os, const wFile& wf);
    friend istream& operator>>(istream& is, wFile& wf);
};

class rwFile : public rFile, public wFile {
public:
    rwFile() : File(), rFile(), wFile() {}
    rwFile(const string& name, const string& d, const string& buf)
        : File(name), rFile(name, d), wFile(name, buf) {}
    rwFile(const rwFile& other)
        : File(other), rFile(other), wFile(other) {}

    virtual ~rwFile() {}

    friend ostream& operator<<(ostream& os, const rwFile& rwf);
    friend istream& operator>>(istream& is, rwFile& rwf);
};


ostream& operator<<(ostream& os, const rFile& rf) {
    os << rf.filename << " - " << rf.data;
    return os;
}

istream& operator>>(istream& is, rFile& rf) {
    is >> rf.filename >> rf.data;
    return is;
}


ostream& operator<<(ostream& os, const wFile& wf) {
    os << wf.filename << " - " << wf.buffer;
    return os;
}

istream& operator>>(istream& is, wFile& wf) {
    is >> wf.filename >> wf.buffer;
    return is;
}


ostream& operator<<(ostream& os, const rwFile& rwf) {
    os << rwf.filename << " - " << rwf.data << " " << rwf.buffer;
    return os;
}

istream& operator>>(istream& is, rwFile& rwf) {
    is >> rwf.filename >> rwf.data >> rwf.buffer;
    return is;
}


void Task3() {
    cout << "test 1"<<endl;
    rFile rf("input.txt", "File_Data_Payload");
    wFile wf("output.txt", "Log_Buffer_Payload");
    rwFile rwf("config.txt", "Active", "Temporary_Buffer");

    cout << rf << endl;
    cout << wf << endl;
    cout << rwf << endl;

    cout<<"test const copy"<<endl;
    rwFile copyOfRwf = rwf;
    cout << copyOfRwf << endl;

    cout << " test user data^ name - data - bufer"<<endl;
    rwFile userFile;
    cin >> userFile;
    cout << userFile << endl;


}
int main()
{
    int choice;

    do {
        cout << endl;
        cout << "MENU" << endl;
        cout << "1 - Task 1" << endl;
        cout << "2 - Task 2" << endl;
        cout << "3 - Task 3" << endl;

        cout << "0 - Exit" << endl;
        cout << "Choose: ";
        cin >> choice;

        switch (choice)
        {
        case 1: Task1(); break;
        case 2: Task2(); break;
        case 3: Task3();break;

        case 0: cout << "Exit program" << endl; break;
        default: cout << "Wrong choice" << endl;
        }

    } while (choice != 0);

    return 0;
}
