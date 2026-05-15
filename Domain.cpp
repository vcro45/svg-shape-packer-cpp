// Domain.cpp

#include "Domain.h"
#include <iostream>



Domain::Domain() : sizex(600), sizey(500) {}

Domain::~Domain() {
    // Free memory allocated to shapes
    for (const Shape* shape_pt : s) {
        delete shape_pt;
    }
}

void Domain::addShape(const Shape* p) {
    s.push_back(p);
}

void Domain::draw() {
    // Check if all shapes fit within the domain
    Rectangle domain_rect(Point(0, 0), sizex, sizey);
    bool all_fit = true;
    for (const Shape* shape_pt : s) {
        if (!shape_pt->fits_in(domain_rect)) {
            all_fit = false;
            break;
        }
    }

    // Check for overlaps
    bool no_overlap = true;
    for (size_t i = 0; i < s.size(); ++i) {
        for (size_t j = i + 1; j < s.size(); ++j) {
            if (s[i]->overlaps(*s[j])) {
                no_overlap = false;
                break;
            }
        }
        if (!no_overlap) {
            break;
        }
    }

    // Determine diagnostic message
    std::string message;
    if (!all_fit) {
        message = "does not fit";
    } else if (!no_overlap) {
        message = "overlap";
    } else {
        message = "ok";
    }

    // Generate SVG output
    std::cout << "<?xml version=\"1.0\" encoding=\"utf-8\" standalone=\"no\"?>\n";
    std::cout << "<svg width=\"700\" height=\"600\"\n";
    std::cout << "xmlns=\"http://www.w3.org/2000/svg\">\n";
    std::cout << "<g transform=\"matrix(1,0,0,-1,50,550)\"\n";
    std::cout << "fill=\"white\" fill-opacity=\"0.5\" stroke=\"black\" stroke-width=\"2\">\n";
    std::cout << "<rect fill=\"lightgrey\" x=\"0\" y=\"0\" width=\"600\" height=\"500\"/>\n";

    for (auto shape : s) {    
        shape->draw();
    }
    std::cout << "</g>\n";
    std::cout << "<g transform=\"matrix(1,0,0,1,50,590)\"\n";
    std::cout << " font-family=\"Arial\" font-size=\"32\">\n";
    std::cout << "<text x=\"0\" y=\"0\">" << message << "</text>" << std::endl;
    std::cout << "</g>" << std::endl;
    std::cout << "</svg>" << std::endl;
}

//END
