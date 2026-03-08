#include <iostream>
#include "httplib.h"
#include <fstream>

using namespace httplib;
using namespace std;

class Car {
	public:
	double Power;
	string Model;
	string Mark;
	string VIN;
	string Color;
	Car(double power, string model, string mark, string vin, string color) {
		Power = power;
		Model = model;
		Mark = mark;
		VIN = vin;
		Color = color;
	}

	void writeToFile() {
		ofstream file("cars.txt", ios::app);
		if (file.is_open()) {
			file << "Power: " << Power << endl;
			file << "Model: " << Model << endl;
			file << "Mark: " << Mark << endl;
			file << "VIN: " << VIN << endl;
			file << "Color: " << Color << endl;
			file << "------------------------" << endl;
			file.close();
		}
		else {
			cout << "Unable to open file" << endl;
		}
	}

};


int main()
{
	Server server;
	server.Get("/", [](const Request&, Response& res)
		{
			ifstream file("public/index.html");
			stringstream st;
			if (file.is_open())
			{
				st << file.rdbuf();
				res.set_content(st.str(), "text/html");
			}
			else {
				res.set_content("Error", "text/plain");
			}

		});

	server.Post("/hello", [](const Request& req, Response& res) {
		if (req.has_param("power") && req.has_param("model") && req.has_param("mark") && req.has_param("VIN") && req.has_param("color"))
		{
			double power = stod(req.get_param_value("power"));
			string model = req.get_param_value("model");
			string mark = req.get_param_value("mark");
			string vin = req.get_param_value("VIN");
			string color = req.get_param_value("color");
			
			Car obj(power, model, mark, vin, color);
			obj.writeToFile();

			cout << "Power: " << power << " Model: " << model  << " Mark: " << mark << " VIN: " << vin << " Color: " << color << endl;
			res.set_content("Params: " + to_string(power) + " " + model + " " + mark + " " + vin + " " + color, "text/plain");
			

		}
		else {
			res.set_content("Not all params provided", "text/plain");
		}
		});

	cout << "Server running at port 8080" << endl;
	server.listen("0.0.0.0", 8080);
}
