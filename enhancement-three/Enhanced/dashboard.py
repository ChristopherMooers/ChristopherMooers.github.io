
"""
CS 499 Milestone Four - Database Enhancement
Christopher Mooers
November 2026

Enhanced from the CS 340 Grazioso Salvare dashboard.

Enhancements:
- Server-side MongoDB pagination
- Environment-based database configuration through AnimalShelter
- Index-compatible rescue filtering
- MongoDB aggregation for breed statistics
- Improved map validation and error handling
- Standalone Dash application
"""

from pathlib import Path
import base64
import math

import dash_leaflet as dl
import plotly.express as px

from dash import Dash, dcc, html, dash_table
from dash import Input, Output, State, ctx
from pymongo.errors import PyMongoError

from animal_shelter import AnimalShelter


# Initialize the enhanced database module
db = AnimalShelter()

PAGE_SIZE = 10


# Build reusable MongoDB rescue queries
def build_query(filter_type):

    rescue_breeds = {
        "Water": [
            "Labrador Retriever",
            "Labrador Retriever Mix",
            "Chesapeake Bay Retriever",
            "Chesapeake Bay Retriever Mix",
            "Newfoundland",
            "Newfoundland Mix"
        ],
        "Mountain": [
            "German Shepherd",
            "German Shepherd Mix",
            "Alaskan Malamute",
            "Alaskan Malamute Mix",
            "Siberian Husky",
            "Siberian Husky Mix"
        ],
        "Disaster": [
            "Doberman Pinscher",
            "Doberman Pinscher Mix",
            "Rottweiler",
            "Rottweiler Mix",
            "Belgian Malinois",
            "Belgian Malinois Mix"
        ]
    }

    if filter_type in rescue_breeds:
        return {
            "animal_type": "Dog",
            "breed": {
                "$in": rescue_breeds[filter_type]
            }
        }

    return {}


# Convert MongoDB documents into dashboard-compatible records
def prepare_records(records):

    for record in records:
        record.pop("_id", None)

    return records


# Load only the first page to establish table columns
initial_records = prepare_records(
    db.read({}, skip=0, limit=PAGE_SIZE)
)

column_names = list(dict.fromkeys(
    key
    for record in initial_records
    for key in record
))


# Initialize the Dash application
app = Dash(__name__)

app.title = "Grazioso Salvare - CS 499"


# Load the original Grazioso Salvare logo
image_path = (
    Path(__file__).parent / "Grazioso Salvare Logo.png"
)

encoded_image = ""

if image_path.exists():
    encoded_image = base64.b64encode(
        image_path.read_bytes()
    ).decode()


# Dashboard layout
app.layout = html.Div([

    html.Div([
        html.Img(
            src=f"data:image/png;base64,{encoded_image}",
            style={"width": "200px"}
        ),

        html.H1("Grazioso Salvare"),

        html.H3("CS 499 - Enhanced Animal Shelter Dashboard"),

        html.P("Christopher Mooers")

    ], style={"textAlign": "center"}),

    html.Hr(),

    dcc.RadioItems(
        id="filter-type",
        options=[
            {"label": "All", "value": "All"},
            {"label": "Water Rescue", "value": "Water"},
            {
                "label": "Mountain/Wilderness Rescue",
                "value": "Mountain"
            },
            {
                "label": "Disaster/Individual Tracking",
                "value": "Disaster"
            },
            {"label": "Reset", "value": "Reset"}
        ],
        value="All",
        labelStyle={
            "display": "inline-block",
            "marginRight": "20px"
        }
    ),

    html.Hr(),

    html.Div(
        id="record-count",
        style={
            "fontWeight": "bold",
            "marginBottom": "10px"
        }
    ),

    dash_table.DataTable(
        id="datatable-id",

        columns=[
            {"name": name, "id": name}
            for name in column_names
        ],

        data=initial_records,

        # MongoDB handles pagination
        page_action="custom",
        page_current=0,
        page_size=PAGE_SIZE,
        page_count=0,

        # Prevent misleading page-only filtering and sorting
        filter_action="none",
        sort_action="none",

        editable=False,
        row_selectable="single",
        selected_rows=[],

        style_table={
            "overflowX": "auto"
        },

        style_cell={
            "textAlign": "left",
            "padding": "8px",
            "minWidth": "100px",
            "maxWidth": "250px",
            "whiteSpace": "normal"
        },

        style_header={
            "backgroundColor": "#244B5A",
            "color": "white",
            "fontWeight": "bold"
        },

        style_data_conditional=[
            {
                "if": {"row_index": "odd"},
                "backgroundColor": "#F2F5F7"
            }
        ]
    ),

    html.Hr(),

    html.Div([

        html.Div(
            id="graph-id",
            style={"flex": "1", "minWidth": "0"}
        ),

        html.Div(
            id="map-id",
            style={"flex": "1", "minWidth": "0"}
        )

    ], style={
        "display": "flex",
        "gap": "20px",
        "flexWrap": "wrap"
    })

], style={
    "padding": "20px",
    "fontFamily": "Arial, sans-serif"
})


# Retrieve only the requested page from MongoDB
@app.callback(
    Output("datatable-id", "data"),
    Output("datatable-id", "page_count"),
    Output("datatable-id", "page_current"),
    Output("datatable-id", "selected_rows"),
    Output("record-count", "children"),
    Input("filter-type", "value"),
    Input("datatable-id", "page_current"),
    Input("datatable-id", "page_size")
)
def update_dashboard(filter_type, page_current, page_size):

    query = build_query(filter_type)

    # Reset pagination when the rescue filter changes
    if ctx.triggered_id == "filter-type":
        page_current = 0

    try:
        total_records = db.collection.count_documents(query)

        page_count = math.ceil(
            total_records / page_size
        )

        # Prevent requesting a page outside the result set
        page_current = max(
            0,
            min(page_current, page_count - 1)
        )

        records = db.read(
            query,
            skip=page_current * page_size,
            limit=page_size
        )

        records = prepare_records(records)

        return (
            records,
            page_count,
            page_current,
            [],
            f"Matching records: {total_records:,}"
        )

    except PyMongoError as error:
        print(f"Dashboard query error: {error}")

        return [], 0, 0, [], "Database query failed."


# Calculate breed statistics directly in MongoDB
@app.callback(
    Output("graph-id", "children"),
    Input("filter-type", "value")
)
def update_graphs(filter_type):

    query = build_query(filter_type)

    pipeline = [
        {"$match": query},

        {"$group": {
            "_id": "$breed",
            "count": {"$sum": 1}
        }},

        {"$sort": {
            "count": -1,
            "_id": 1
        }},

        {"$limit": 10}
    ]

    try:
        results = list(
            db.collection.aggregate(pipeline)
        )

        if not results:
            return html.P("No matching breed data.")

        breeds = [
            item["_id"] or "Unknown"
            for item in results
        ]

        counts = [
            item["count"]
            for item in results
        ]

        figure = px.bar(
            x=breeds,
            y=counts,
            labels={
                "x": "Breed",
                "y": "Number of Animals"
            },
            title="Top 10 Breeds in Filtered Results"
        )

        return dcc.Graph(figure=figure)

    except PyMongoError as error:
        print(f"Aggregation error: {error}")

        return html.P("Unable to retrieve breed statistics.")


# Display the location of the selected animal
@app.callback(
    Output("map-id", "children"),
    Input("datatable-id", "data"),
    Input("datatable-id", "selected_rows")
)
def update_map(records, selected_rows):

    default_center = [30.75, -97.48]

    map_children = [
        dl.TileLayer()
    ]

    center = default_center

    if records and selected_rows:

        row_index = selected_rows[0]

        if 0 <= row_index < len(records):

            animal = records[row_index]

            try:
                latitude = float(
                    animal.get("location_lat")
                )

                longitude = float(
                    animal.get("location_long")
                )

                # Validate geographic coordinates
                if (
                    math.isfinite(latitude)
                    and math.isfinite(longitude)
                    and -90 <= latitude <= 90
                    and -180 <= longitude <= 180
                ):

                    center = [latitude, longitude]

                    map_children.append(
                        dl.Marker(
                            position=center,
                            children=[
                                dl.Tooltip(
                                    animal.get("breed")
                                    or "Unknown Breed"
                                ),

                                dl.Popup([
                                    html.H4("Animal Name"),

                                    html.P(
                                        animal.get("name")
                                        or "Unknown"
                                    ),

                                    html.P(
                                        animal.get("breed")
                                        or "Unknown Breed"
                                    )
                                ])
                            ]
                        )
                    )

            except (TypeError, ValueError):
                pass

    return dl.Map(
        children=map_children,
        center=center,
        zoom=10,
        style={
            "width": "100%",
            "height": "450px"
        }
    )


# Run the standalone dashboard
if __name__ == "__main__":
    app.run(
        host="127.0.0.1",
        port=8050,
        debug=False
    )
