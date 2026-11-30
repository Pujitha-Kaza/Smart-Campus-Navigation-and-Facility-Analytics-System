/*
 * File: FacilityDatabase.cpp
 * Purpose: Implements facility file validation, ordered display, and ID search.
 * Author: Charvi
 */

#include "FacilityDatabase.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <ostream>
#include <utility>

// Initializes an empty facility list and its index.
FacilityDatabase::FacilityDatabase() : facilities(), index(kInitialCapacity) {}

// Loads each valid facility once and reports line-specific warnings and diagnostics.
FacilityLoadResult FacilityDatabase::loadFromFile(
    const std::string& filename,
    const std::vector<std::string>& buildings,
    std::ostream& output,
    std::ostream& errors) {
    facilities.clear();
    index = FacilityHashTable(kInitialCapacity);
    FacilityLoadResult result;
    const std::string shownFilename = filenameOnly(filename);
    std::ifstream input(filename);
    if (!input.is_open()) {
        errors << "Error: could not open " << shownFilename << ".\n";
        output << shownFilename << ": 0 accepted, 0 rejected; hash capacity "
               << index.capacity() << ", entries " << index.size()
               << ", collisions " << index.collisionCount() << '\n';
        result.capacity = index.capacity();
        return result;
    }

    std::vector<std::string> acceptedBuildings;
    for (const std::string& building : buildings) {
        const std::string cleaned = trim(building);
        if (!cleaned.empty()) acceptedBuildings.push_back(cleaned);
    }

    std::string line;
    std::size_t lineNumber = 0;
    while (std::getline(input, line)) {
        ++lineNumber;
        const auto firstNonWhitespace = std::find_if_not(
            line.begin(), line.end(), [](unsigned char character) {
                return std::isspace(character) != 0;
            });
        if (firstNonWhitespace == line.end() || *firstNonWhitespace == '#') continue;

        const std::vector<std::string> fields = split(line);
        std::string reason;
        Facility facility;
        if (fields.size() != 4) {
            reason = "expected exactly 4 fields";
        } else {
            facility.id = uppercase(trim(fields[0]));
            facility.name = trim(fields[1]);
            const std::string requestedBuilding = trim(fields[2]);
            facility.category = trim(fields[3]);
            if (!validId(facility.id)) {
                reason = "facility ID must be F followed by exactly three digits";
            } else if (facility.name.empty() || requestedBuilding.empty() || facility.category.empty()) {
                reason = "facility name, building name, and category must not be empty";
            } else if (index.find(facility.id) != nullptr) {
                reason = "duplicate facility ID " + facility.id;
            } else {
                for (const std::string& building : acceptedBuildings) {
                    if (uppercase(building) == uppercase(requestedBuilding)) {
                        facility.building = building;
                        break;
                    }
                }
                if (facility.building.empty()) reason = "unknown building " + requestedBuilding;
            }
        }

        if (!reason.empty()) {
            ++result.rejected;
            errors << "Warning: " << shownFilename << " line " << lineNumber
                   << ": " << reason << ".\n";
            continue;
        }
        index.insert(facility);
        facilities.push_back(facility);
        ++result.accepted;
    }

    result.capacity = index.capacity();
    result.entries = index.size();
    result.collisions = index.collisionCount();
    output << shownFilename << ": " << result.accepted << " accepted, "
           << result.rejected << " rejected; hash capacity " << result.capacity
           << ", entries " << result.entries << ", collisions " << result.collisions << '\n';
    return result;
}

// Prints records in accepted input order, followed by the total count.
void FacilityDatabase::display(std::ostream& output) const {
    if (facilities.empty()) output << "No facilities are loaded.\n";
    for (const Facility& facility : facilities) {
        displayFacility(facility, output);
    }
    output << "Total facilities: " << facilities.size() << '\n';
}

// Validates the normalized input and prints a specific invalid, missing, or found result.
bool FacilityDatabase::searchById(const std::string& id, std::ostream& output) const {
    const std::string normalizedId = uppercase(trim(id));
    if (!validId(normalizedId)) {
        output << "Invalid facility ID. ID must be F followed by exactly three digits.\n";
        return false;
    }
    const Facility* facility = index.find(normalizedId);
    if (facility == nullptr) {
        output << "Facility " << normalizedId << " was not found.\n";
        return false;
    }
    displayFacility(*facility, output);
    return true;
}

// Prints every exact name match in accepted file order and returns the count.
std::size_t FacilityDatabase::searchByName(const std::string& name, std::ostream& output) const {
    const std::string requestedName = uppercase(trim(name));
    std::size_t matches = 0;
    for (const Facility& facility : facilities) {
        if (uppercase(facility.name) == requestedName) {
            displayFacility(facility, output);
            ++matches;
        }
    }
    if (matches == 0) output << "No facilities found with that name.\n";
    output << "Matching facilities: " << matches << '\n';
    return matches;
}

// Prints every exact category match in accepted file order and returns the count.
std::size_t FacilityDatabase::searchByCategory(const std::string& category,
                                               std::ostream& output) const {
    const std::string requestedCategory = uppercase(trim(category));
    std::size_t matches = 0;
    for (const Facility& facility : facilities) {
        if (uppercase(facility.category) == requestedCategory) {
            displayFacility(facility, output);
            ++matches;
        }
    }
    if (matches == 0) output << "No facilities found in that category.\n";
    output << "Matching facilities: " << matches << '\n';
    return matches;
}

// Groups case-insensitively while retaining the first accepted category spelling.
void FacilityDatabase::displayCategoryReport(std::ostream& output) const {
    output << "Facility category report:\n";
    if (facilities.empty()) {
        output << "No facility categories are available.\n"
               << "Total facilities: 0\n";
        return;
    }

    std::vector<std::pair<std::string, std::size_t>> categoryCounts;
    for (const Facility& facility : facilities) {
        const std::string normalizedCategory = uppercase(facility.category);
        auto found = std::find_if(categoryCounts.begin(), categoryCounts.end(),
            [&normalizedCategory](const auto& entry) {
                return uppercase(entry.first) == normalizedCategory;
            });
        if (found == categoryCounts.end()) {
            categoryCounts.emplace_back(facility.category, 1);
        } else {
            ++found->second;
        }
    }

    const std::ios::fmtflags originalFlags = output.flags();
    const std::streamsize originalPrecision = output.precision();
    output << std::fixed << std::setprecision(1);
    for (const auto& entry : categoryCounts) {
        const double percentage = static_cast<double>(entry.second) * 100.0
                                / static_cast<double>(facilities.size());
        output << "Category: " << entry.first << " | Count: " << entry.second
               << " | Percentage: " << percentage << "%\n";
    }
    output.flags(originalFlags);
    output.precision(originalPrecision);
    output << "Total facilities: " << facilities.size() << '\n';
}

// Reports ordered facility count.
std::size_t FacilityDatabase::size() const { return facilities.size(); }

// Reports current index capacity.
std::size_t FacilityDatabase::capacity() const { return index.capacity(); }

// Reports current accepted collision count.
std::size_t FacilityDatabase::collisionCount() const { return index.collisionCount(); }

// Removes only spaces, tabs, and carriage returns from the outside of a field.
std::string FacilityDatabase::trim(const std::string& text) {
    const std::string whitespace = " \t\r";
    const std::size_t first = text.find_first_not_of(whitespace);
    if (first == std::string::npos) return "";
    const std::size_t last = text.find_last_not_of(whitespace);
    return text.substr(first, last - first + 1);
}

// Converts ASCII letters while leaving all other bytes unchanged.
std::string FacilityDatabase::uppercase(const std::string& text) {
    std::string result = text;
    for (char& character : result) {
        character = static_cast<char>(std::toupper(static_cast<unsigned char>(character)));
    }
    return result;
}

// Writes a facility in the common display format.
void FacilityDatabase::displayFacility(const Facility& facility, std::ostream& output) {
    output << "ID: " << facility.id << " | Name: " << facility.name
           << " | Building: " << facility.building
           << " | Category: " << facility.category << '\n';
}

// Accepts exactly one F and three decimal digits.
bool FacilityDatabase::validId(const std::string& id) {
    return id.size() == 4 && id[0] == 'F'
        && std::isdigit(static_cast<unsigned char>(id[1])) != 0
        && std::isdigit(static_cast<unsigned char>(id[2])) != 0
        && std::isdigit(static_cast<unsigned char>(id[3])) != 0;
}

// Splits by pipe and keeps empty fields, including trailing empties.
std::vector<std::string> FacilityDatabase::split(const std::string& line) {
    std::vector<std::string> fields;
    std::size_t begin = 0;
    for (std::size_t position = 0; position <= line.size(); ++position) {
        if (position == line.size() || line[position] == '|') {
            fields.push_back(line.substr(begin, position - begin));
            begin = position + 1;
        }
    }
    return fields;
}

// Returns the filename component for concise diagnostics.
std::string FacilityDatabase::filenameOnly(const std::string& path) {
    const std::size_t separator = path.find_last_of("/\\");
    return separator == std::string::npos ? path : path.substr(separator + 1);
}
