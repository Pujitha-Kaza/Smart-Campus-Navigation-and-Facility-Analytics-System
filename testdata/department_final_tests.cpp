/*
 * File: department_final_tests.cpp
 * Purpose: Verifies Final-submission DepartmentTree operations as they are added.
 * Author: Gonul
 */

#include "DepartmentTree.h"

#include <cassert>
#include <iostream>
#include <sstream>
#include <string>

int main() {
    DepartmentTree emptyTree;
    std::ostringstream emptyOutput;
    emptyTree.displayPostorder(emptyOutput);
    assert(emptyOutput.str() == "No departments are loaded.\n");

    DepartmentTree tree;
    std::ostringstream loadOutput;
    std::ostringstream loadErrors;
    const DepartmentLoadResult result =
        tree.loadFromFile("data/departments.txt", loadOutput, loadErrors);

    assert(result.accepted == 7);
    assert(result.rejected == 0);
    assert(loadErrors.str().empty());

    std::ostringstream postorderOutput;
    tree.displayPostorder(postorderOutput);
    assert(postorderOutput.str()
           == "Computer Science -> Electrical Engineering -> "
              "College of Engineering -> Mathematics -> Physics -> "
              "College of Science -> University\n");

    std::cout << "Department postorder tests passed.\n";
    return 0;
}
