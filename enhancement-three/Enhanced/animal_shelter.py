# CS 499 Milestone Four - Enhancement Three
# Database Enhancement
# Enhanced from CS 340 Project Two (April 2026)
# Christopher Mooers
# November 2026

import os
from pymongo import MongoClient, ASCENDING
from pymongo.errors import PyMongoError


class AnimalShelter:
    """MongoDB CRUD operations for the animal shelter database."""

    def __init__(self, username=None, password=None):
        # Configurable database connection
        uri = os.getenv("MONGODB_URI", "mongodb://localhost:27017")

        # Support authenticated connections when credentials are provided
        if username is not None and password is not None:
            self.client = MongoClient(
                uri,
                username=username,
                password=password,
                authSource="admin",
                serverSelectionTimeoutMS=5000
            )
        else:
            self.client = MongoClient(
                uri,
                serverSelectionTimeoutMS=5000
            )

        # Configurable database and collection names
        db_name = os.getenv("MONGODB_DATABASE", "AAC")
        collection_name = os.getenv("MONGODB_COLLECTION", "animals")

        self.database = self.client[db_name]
        self.collection = self.database[collection_name]

        # Verify database connectivity
        self.client.admin.command("ping")

    def create_indexes(self):
        """Create indexes to support efficient rescue filtering."""

        self.collection.create_index(
            [("animal_type", ASCENDING)],
            name="animal_type_1"
        )

        self.collection.create_index(
            [
                ("animal_type", ASCENDING),
                ("breed", ASCENDING),
                ("sex_upon_outcome", ASCENDING),
                ("age_upon_outcome_in_weeks", ASCENDING)
            ],
            name="rescue_filter_index"
        )

    def create(self, data: dict) -> bool:
        """Insert a valid animal document."""

        if not isinstance(data, dict) or not data:
            return False

        try:
            result = self.collection.insert_one(data)
            return result.acknowledged

        except PyMongoError as e:
            print(f"Create error: {e}")
            return False

    def read(self, query: dict, skip=0, limit=0) -> list:
        """Retrieve matching documents with optional pagination."""

        if not isinstance(query, dict):
            return []

        if not isinstance(skip, int) or skip < 0:
            return []

        if not isinstance(limit, int) or limit < 0:
            return []

        try:
            cursor = self.collection.find(query)

            # Consistent ordering for pagination
            cursor = cursor.sort("_id", ASCENDING)

            if skip > 0:
                cursor = cursor.skip(skip)

            if limit > 0:
                cursor = cursor.limit(limit)

            return list(cursor)

        except PyMongoError as e:
            print(f"Read error: {e}")
            return []

    def count(self, query: dict) -> int:
        """Count matching documents for dashboard pagination."""

        if not isinstance(query, dict):
            return 0

        try:
            return self.collection.count_documents(query)

        except PyMongoError as e:
            print(f"Count error: {e}")
            return 0

    def update(self, query: dict, new_values: dict) -> int:
        """Update matching documents using validated input."""

        # Prevent accidental updates to the entire collection
        if not isinstance(query, dict) or not query:
            return 0

        if not isinstance(new_values, dict) or not new_values:
            return 0

        try:
            result = self.collection.update_many(
                query,
                {"$set": new_values}
            )

            return result.modified_count

        except PyMongoError as e:
            print(f"Update error: {e}")
            return 0

    def delete(self, query: dict) -> int:
        """Delete matching documents using a nonempty query."""

        # Prevent accidental deletion of the entire collection
        if not isinstance(query, dict) or not query:
            return 0

        try:
            result = self.collection.delete_many(query)
            return result.deleted_count

        except PyMongoError as e:
            print(f"Delete error: {e}")
            return 0

    def close(self):
        """Release database connection resources."""

        self.client.close()