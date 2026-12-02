# CS 499: Computer Science Capstone

## Enhancement Three – Databases

**Author:** Christopher Mooers  
**Institution:** Southern New Hampshire University  
**Original Course:** CS 340 – Client/Server Development  
**Enhancement Date:** November 2026  

---

## Project Overview

The Grazioso Salvare Animal Shelter Dashboard is a full-stack application developed using Python, MongoDB, and Dash. The application connects to the Austin Animal Center (AAC) dataset and provides an interactive interface for viewing, filtering, and analyzing animal shelter records.

Originally developed for CS 340, this application was enhanced for the CS 499 Computer Science Capstone to demonstrate database optimization, secure database configuration, efficient data retrieval, and improved application scalability.

The enhanced application maintains the core functionality of the original dashboard while improving the underlying database architecture and data management processes.

## Project Motivation

The motivation behind this enhancement was to improve the efficiency, security, and maintainability of the original database-driven application.

The original dashboard retrieved entire result sets from MongoDB and performed pagination within the client interface. While functional for smaller datasets, this approach can introduce unnecessary data transfer and memory consumption as the database grows.

The enhanced application addresses these limitations through database indexing, server-side pagination, improved CRUD operations, and more secure credential management.

## Original vs. Enhanced Application

| Feature | Original Application | Enhanced Application |
|---|---|---|
| Database credentials | Hardcoded credentials | Environment-based configuration |
| Database queries | Basic MongoDB queries | Indexed query optimization |
| Pagination | Client-side pagination | Server-side pagination |
| Table data retrieval | Entire matching dataset | Limited records per table page |
| CRUD operations | Basic implementation | Improved validation and error handling |
| Query performance | No documented benchmark | Before-and-after execution analysis |
| Dashboard framework | JupyterDash | Modern Dash application |
| Map handling | Positional column references | Named fields and defensive handling |
| Dashboard interface | Basic interactive layout | Improved styling and record counts |
| Dependency management | Manual library installation | Versioned requirements.txt file |
| Development environment | Codio and Jupyter Notebook | Local Python and Visual Studio Code |

## Database Enhancements

### 1. Secure Database Configuration

Database connection configuration was separated from the dashboard source code to reduce the risks associated with hardcoded credentials.

Environment-based configuration allows the application to operate across different development environments without requiring sensitive credentials to be embedded directly within the source code.

This approach improves maintainability and supports more secure application development practices.

### 2. Database Indexing

MongoDB indexes were implemented to improve query efficiency and reduce the number of documents examined during searches.

A compound index was created to support queries involving multiple animal characteristics, including:

- Animal type
- Breed
- Sex upon outcome
- Age upon outcome in weeks

The compound index uses the following fields:

- animal_type
- breed
- sex_upon_outcome
- age_upon_outcome_in_weeks

MongoDB execution statistics were used to evaluate query performance before and after applying the compound index.

### 3. Query Performance Analysis

The database contained 10,000 animal shelter records during performance testing.

A representative query was used to identify dogs matching specific breed, sex, and age criteria.

| Performance Metric | Without Index | With Compound Index |
|---|---:|---:|
| Documents examined | 10,000 | 17 |
| Documents returned | 17 | 17 |
| Execution time | 8 ms | 0 ms |
| Query execution strategy | COLLSCAN | IXSCAN + FETCH |

The compound index reduced the number of documents examined by approximately 99.83% while returning the same 17 matching records.

The reported execution time of 0 ms reflects MongoDB's measurement resolution rather than an absence of processing time.

These results demonstrate the effectiveness of indexing for the tested query and highlight the importance of database design when developing scalable applications.

Performance improvements may vary depending on query structure, dataset size, available indexes, and system resources.

#### Before Compound Index

![Query performance before indexing](Compound_Index_Before.png)

**Figure 1:** MongoDB execution statistics before applying the compound index. The query examined all 10,000 documents to return 17 matching records.

#### After Compound Index

![Query performance after indexing](Compound_Index_After.png)

**Figure 2:** MongoDB execution statistics after applying the compound index. The query examined only 17 documents while returning the same results.

### 4. Server-Side Pagination

The original dashboard retrieved all matching documents before displaying individual pages within the data table.

The enhanced CRUD module supports MongoDB's `skip()` and `limit()` methods, allowing the application to retrieve only the records needed for the requested table page.

Documents are sorted by their unique MongoDB `_id` field to provide consistent ordering during pagination.

Pagination testing retrieved two consecutive pages containing 25 records each, with zero overlapping document identifiers.

This enhancement reduces unnecessary data transfer and memory consumption for table operations.

The dashboard also displays the total number of matching records, allowing users to understand the size of the filtered dataset while navigating individual pages.

![Server-side pagination test](Pagination_Test.png)

**Figure 3:** Pagination testing demonstrating two consecutive pages containing 25 records each with zero overlapping document identifiers.

### 5. Improved CRUD Operations

The AnimalShelter class provides a reusable interface for database operations.

The enhanced module incorporates input validation, exception handling, and database connection management.

Additional safeguards prevent update and delete operations from executing with empty query dictionaries, reducing the risk of accidentally modifying or deleting an entire collection.

These safeguards reduce the risk of unintended database modifications but do not prevent every possible overly broad query. Additional authorization controls and query validation would be appropriate in a production environment.

![CRUD safety testing](CRUD_Safety_Test.png)

**Figure 4:** Testing of the enhanced CRUD module's input validation and database safety mechanisms.

## CRUD Functionality

| Operation | Description |
|---|---|
| Create | Inserts a new document into MongoDB |
| Read | Retrieves matching documents with optional pagination |
| Update | Modifies documents matching a nonempty query |
| Delete | Removes documents matching a nonempty query |

### Example Usage

```python
from animal_shelter import AnimalShelter

shelter = AnimalShelter()

# Retrieve the first 25 records
page_one = shelter.read({}, skip=0, limit=25)

# Retrieve the next 25 records
page_two = shelter.read({}, skip=25, limit=25)

print("Page 1 records:", len(page_one))
print("Page 2 records:", len(page_two))

shelter.close()
```

The reusable CRUD module separates database operations from the dashboard interface, improving maintainability and allowing database functionality to be reused in future applications.

## Dashboard Features

The enhanced dashboard provides the following features:

- Interactive animal shelter data table
- Server-side pagination
- Dynamic matching record counts
- Water Rescue filtering
- Mountain/Wilderness Rescue filtering
- Disaster/Individual Tracking filtering
- Reset functionality
- Dynamic top-ten breed visualization
- Interactive geolocation map
- Animal name and breed information through map popups
- Defensive handling of missing animal information
- Improved dashboard styling and readability

The chart uses a MongoDB aggregation pipeline to calculate the top ten breeds across the filtered result set, while the data table retrieves records for the requested page.

![Enhanced animal shelter dashboard](Enhanced_Dashboard_Map.png)

**Figure 5:** Enhanced Grazioso Salvare dashboard demonstrating the interactive data table, breed visualization, geolocation map, and selected animal information.

## Technologies Used

- Python 3.12
- MongoDB Community Server
- PyMongo
- Dash
- Pandas
- Plotly Express
- Dash Leaflet
- Visual Studio Code
- MongoDB Compass

PyMongo provides an interface between Python and MongoDB. Dash provides the interactive dashboard framework, while Plotly Express and Dash Leaflet support data visualization and geographic information.

MongoDB Compass was used to inspect the database, manage indexes, and evaluate query execution statistics.

Visual Studio Code was used to develop, execute, and test the enhanced Python application.

## Project Structure

The enhanced project contains the following files:

```text
Enhanced/
├── animal_shelter.py
├── dashboard.py
├── Compound_Index_After.png
├── Compound_Index_Before.png
├── CRUD_Safety_Test.png
├── Enhanced_Dashboard_Map.png
├── Grazioso Salvare Logo.png
├── Pagination_Test.png
├── README.md
└── requirements.txt
```

| File | Purpose |
|---|---|
| animal_shelter.py | Enhanced MongoDB CRUD module |
| dashboard.py | Enhanced interactive Dash application |
| aac_shelter_outcomes.csv | Required local dataset; not included in the public repository |
| Grazioso Salvare Logo.png | Dashboard branding asset |
| requirements.txt | Versioned Python dependencies |
| README.md | Project documentation |
| PNG testing screenshots | Evidence of enhancements and testing |

## Getting Started

### Prerequisites

- Python 3.12 or a compatible Python version
- MongoDB Community Server
- MongoDB Compass (optional)
- MongoDB Database Tools for command-line CSV import
- Austin Animal Center dataset

### Install Python Dependencies

From the Enhanced project directory, install the required Python libraries using the provided requirements.txt file:

```powershell
python -m pip install -r requirements.txt
```

The requirements file contains the specific versions of the primary Python libraries used during enhancement development and testing.

This supports reproducibility and simplifies application setup.

### Database Setup

Ensure MongoDB Community Server is installed and running.

Obtain the Austin Animal Center dataset separately from an authorized source and import it into MongoDB. The CSV is not distributed with this public portfolio copy pending verification of redistribution permissions.

The database used during enhancement testing was:

- Database: AAC
- Collection: animals
- Dataset: aac_shelter_outcomes.csv
- Host: localhost
- Port: 27017

The dataset can be imported using MongoDB Compass or MongoDB Database Tools.

When using MongoDB Compass:

1. Connect to the local MongoDB server.
2. Create a database named AAC if it does not already exist.
3. Create a collection named animals.
4. Import aac_shelter_outcomes.csv into the animals collection.
5. Verify that the dataset was imported successfully.

Configure the database connection using the settings supported by animal_shelter.py. For example, in PowerShell:

```powershell
$env:MONGODB_URI = "mongodb://localhost:27017"
$env:MONGODB_DATABASE = "AAC"
$env:MONGODB_COLLECTION = "animals"
```

These values are the local development defaults. For authenticated connections, supply a securely configured authenticated URI through MONGODB_URI; do not commit credentials.

For authenticated MongoDB environments, configure the appropriate credentials without storing sensitive information directly in the application source code.

The local development environment used during enhancement testing did not require credentials to be embedded in the dashboard.

### Creating the Compound Index

Using MongoDB Compass, navigate to the AAC database and select the animals collection.

Open the Indexes tab and create a compound index using the following fields in ascending order:

| Field | Index Direction |
|---|---|
| animal_type | Ascending (1) |
| breed | Ascending (1) |
| sex_upon_outcome | Ascending (1) |
| age_upon_outcome_in_weeks | Ascending (1) |

Alternatively, the index can be created using the MongoDB shell:

```javascript
use AAC

db.animals.createIndex({
    animal_type: 1,
    breed: 1,
    sex_upon_outcome: 1,
    age_upon_outcome_in_weeks: 1
})
```

The index supports queries involving the indexed animal characteristics.

### Query Performance Verification

The following representative query can be used to evaluate database execution statistics:

```javascript
db.animals.find({
    animal_type: "Dog",
    breed: "Labrador Retriever Mix",
    sex_upon_outcome: "Intact Female",
    age_upon_outcome_in_weeks: {
        $gte: 26,
        $lte: 156
    }
}).explain("executionStats")
```

Relevant execution statistics include:

- nReturned
- totalDocsExamined
- totalKeysExamined
- executionTimeMillis
- Winning query execution plan

These statistics provide measurable evidence of database query performance.

### Running the Dashboard

Open a terminal in the Enhanced project directory and run:

```powershell
python dashboard.py
```

Once the development server starts, open a web browser and navigate to:

```text
http://127.0.0.1:8050
```

The dashboard will allow users to interact with the animal shelter dataset through rescue category filters, paginated records, charts, and an interactive map.

To stop the development server, press Ctrl+C in the terminal.

The application is configured for local development and demonstration rather than production deployment.

## Testing and Verification

The enhanced application was tested using Python terminal commands, MongoDB execution statistics, and manual dashboard interaction.

| Test | Result |
|---|---|
| Python module import | Passed |
| MongoDB connection | Passed |
| Retrieval of 10,000 records | Passed |
| Representative filtered database query | Passed |
| Compound index performance comparison | Completed |
| Pagination: first page of 25 records | Passed |
| Pagination: second page of 25 records | Passed |
| Pagination: zero overlapping records | Passed |
| Dashboard initialization | Passed |
| Water Rescue filter | Passed |
| Mountain/Wilderness Rescue filter | Passed |
| Disaster/Individual Tracking filter | Passed |
| Dynamic chart updates | Passed |
| Interactive map markers and popups | Passed |
| Dashboard page navigation | Passed |
| Dependency file generation | Completed |

Supporting screenshots are included in the enhanced project directory to document database performance, pagination, CRUD safety testing, and dashboard functionality.

Testing focused on database retrieval, performance optimization, input safeguards, and dashboard integration. Additional automated testing would be beneficial for verifying all CRUD operations and identifying potential regressions.

## Challenges and Lessons Learned

One challenge encountered during the enhancement process was transitioning from client-side pagination to server-side pagination without disrupting the existing dashboard functionality.

This required coordinating database queries, page navigation, record counts, and dashboard callbacks.

Another challenge involved evaluating MongoDB query performance. Rather than assuming that an index improved performance, execution statistics were examined to compare the number of documents processed before and after indexing.

The enhancement process also required adapting the original Jupyter-based application to a local Python development environment using Visual Studio Code and a modern version of Dash.

This involved updating application dependencies, establishing a local MongoDB connection, and modifying the dashboard to operate as a standalone Python application.

These challenges reinforced the importance of iterative development, performance measurement, defensive programming, and testing individual components before integrating them into a complete application.

## Design Trade-offs and Future Improvements

Database indexes improve read performance but introduce additional storage requirements and maintenance overhead during write operations.

Offset-based pagination using `skip()` and `limit()` is straightforward to implement, but large offsets can become less efficient as a dataset grows.

Sorting by the unique MongoDB `_id` field provides consistent ordering for an unchanged dataset. However, concurrent insertions or deletions may affect offset-based pagination.

Although server-side pagination reduces the amount of data retrieved for individual table pages, other dashboard operations, including visualizations, may have different data retrieval requirements.

The measured compound index improvement applies specifically to the representative query used during testing. Additional query analysis would be necessary to determine the effectiveness of indexing across all dashboard filters.

Future improvements could include:

- Cursor-based pagination for larger datasets
- Additional query-specific index analysis
- Further optimization of existing MongoDB aggregation pipelines for dashboard visualizations
- Automated CRUD and integration testing
- Database-level schema validation
- More restrictive database access permissions
- Structured application logging
- Production deployment configuration

## CS 499 Course Outcome Alignment

This enhancement demonstrates the following computer science program outcomes:

### Outcome Three

Design and evaluate computing solutions using algorithmic principles, computing practices, and appropriate consideration of design trade-offs.

Demonstrated through:

- Database indexing
- Query execution analysis
- Server-side pagination
- Evaluation of database performance
- Consideration of indexing and pagination trade-offs

### Outcome Four

Demonstrate the ability to use innovative techniques, skills, and tools in computing practices.

Demonstrated through:

- MongoDB and PyMongo
- MongoDB Compass
- Database performance evaluation
- Modern Dash application development
- Visual Studio Code
- Dependency management and documentation

### Outcome Five

Develop a security mindset that anticipates vulnerabilities and incorporates appropriate safeguards.

Demonstrated through:

- Improved credential management
- Input validation
- Exception handling
- Database connection management
- Safeguards against unintended database modifications
- Recognition of additional production security requirements

## Conclusion

The enhanced Grazioso Salvare dashboard demonstrates growth in database design, application development, security awareness, and performance optimization.

By improving the original CS 340 artifact, this project demonstrates how an existing application can be adapted to become more efficient, maintainable, and scalable while preserving its core functionality.

The measured reduction in documents examined during the representative database query provides tangible evidence of the effectiveness of database indexing.

The implementation of server-side pagination, improved CRUD safeguards, and environment-based configuration further demonstrates the application of computer science principles to a practical database-driven application.

This enhancement represents continued professional growth and demonstrates the importance of evaluating existing software, identifying opportunities for improvement, and implementing solutions supported by measurable results.

## Contact

Christopher Mooers

GitHub: https://github.com/ChristopherMooers

Portfolio: https://christophermooers.github.io/