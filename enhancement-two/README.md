# Enhancement Two: Algorithms and Data Structures

## Customer Management Application

**Author:** Christopher Mooers  
**Original Course:** CS 410  
**Capstone Course:** CS 499 - Computer Science Capstone  
**Technologies:** C++, Standard Template Library (STL), Microsoft Visual Studio  
**Enhancement Completed:** November 2026

## Project Overview

This artifact demonstrates improvements in algorithm efficiency, data organization, software maintainability, and the practical application of data structures.

The original customer management application was developed in CS 410 and used individual global variables to manage customer service selections. Although the original application provided functional customer management capabilities, its design limited scalability and maintainability.

The enhanced application introduces structured customer records and modern C++ data structures to improve the organization, retrieval, and presentation of customer information.

## Implemented Enhancements

- Introduced a Customer struct to encapsulate related customer information.
- Replaced individual global customer variables with structured records.
- Implemented std::unordered_map for efficient customer lookup.
- Utilized std::vector to organize customer records for display.
- Implemented alphabetical sorting using std::sort.
- Improved code organization and maintainability.
- Preserved the application's core customer management functionality.

## Algorithm and Data Structure Improvements

| Component | Original Implementation | Enhanced Implementation |
| --- | --- | --- |
| Customer representation | Individual global variables | Customer struct |
| Customer lookup | Individual conditional checks | Hash-based lookup |
| Customer organization | Fixed customer records | Structured data collections |
| Customer display | Fixed display order | Alphabetical sorting |
| Scalability | Limited by hardcoded variables | More adaptable data structures |

## Algorithm Complexity

The enhanced application uses data structures and algorithms selected according to their intended purpose.

- Customer lookup using std::unordered_map: average O(1), worst-case O(n).
- Traversing customer records: O(n).
- Alphabetical sorting using std::sort: O(n log n).

The use of a hash-based data structure improves the scalability of customer lookup, while sorting provides a consistent and organized presentation of customer records.

These complexity values describe the theoretical behavior of the selected algorithms and data structures rather than measured execution times.

## Skills Demonstrated

- Algorithm design and analysis
- Data structure selection
- Structured programming
- C++ Standard Template Library
- Software refactoring
- Computational complexity analysis
- Software testing and validation
- Maintainable software development

## Testing and Validation

The enhanced application was compiled and executed in Microsoft Visual Studio.

Validation focused on preserving the original application's functionality while introducing structured customer records, efficient lookup, and alphabetical sorting.

Testing evidence accompanies the enhanced artifact.

## Security Considerations

The original authentication mechanism is retained for academic demonstration purposes.

Although this enhancement improves algorithms and data structures, the authentication mechanism is not intended for production use. A production implementation would require additional security controls, including secure credential storage and authentication management.

## Course Outcomes

This enhancement demonstrates the application of algorithmic principles, appropriate data structure selection, and industry-standard software development practices.

The project also demonstrates the ability to evaluate existing software, recognize design limitations, and implement improvements that support scalability and maintainability.

## Instructor Feedback

Milestone Three received a score of 40/40.

The instructor indicated that the submission addressed the key requirements and effectively explained the artifact selection and demonstrated skills. No major areas requiring improvement were identified.

## Project Files

- Original source code
- Enhanced source code
- Testing evidence
- Reflective narrative

## Conclusion

This enhancement demonstrates my growth in evaluating existing software and selecting appropriate algorithms and data structures to improve its design.

By replacing individual global variables with structured customer records and implementing hash-based lookup and alphabetical sorting, I developed a more organized, maintainable, and adaptable application.

The experience reinforced the importance of selecting data structures based on application requirements and understanding the tradeoffs associated with different algorithmic approaches.

## Contact

Christopher Mooers

[GitHub](https://github.com/ChristopherMooers)

[Professional ePortfolio](https://christophermooers.github.io/)
