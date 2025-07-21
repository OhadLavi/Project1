#include <iostream>
#include "tinyxml2.h"

int main() {
    tinyxml2::XMLDocument doc;
    if (doc.LoadFile("data2.xml") != tinyxml2::XML_SUCCESS) {
        std::cerr << "Failed to load XML file." << std::endl;
        return 1;
    }

    tinyxml2::XMLElement* root = doc.FirstChildElement("StructDefinitions");
    for (tinyxml2::XMLElement* structElem = root->FirstChildElement("MyMessages");
         structElem != nullptr;
         structElem = structElem->NextSiblingElement("MyMessages")) {

        const char* structName = structElem->Attribute("name");
        std::cout << "Struct: " << (structName ? structName : "") << std::endl;

        for (tinyxml2::XMLElement* fieldElem = structElem->FirstChildElement("MayField");
             fieldElem != nullptr;
             fieldElem = fieldElem->NextSiblingElement("MayField")) {

            const char* fieldName = fieldElem->Attribute("name");
            const char* fieldSize = fieldElem->Attribute("size");
            const char* fieldPosition = fieldElem->Attribute("position");
            tinyxml2::XMLElement* propElem = fieldElem->FirstChildElement("Properties");
            const char* fieldType = propElem ? propElem->Attribute("type") : "";

            std::cout << "  Field: " << (fieldName ? fieldName : "")
                      << ", Size: " << (fieldSize ? fieldSize : "")
                      << ", Position: " << (fieldPosition ? fieldPosition : "")
                      << ", Type: " << (fieldType ? fieldType : "") << std::endl;
        }
    }
    return 0;
}