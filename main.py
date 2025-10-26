import pyodbc
import pandas as pd
import os
from dotenv import load_dotenv

# Load environment variables from .env file
load_dotenv()

def get_odbc_connection_string(host, username, password, **kwargs):
    """
    Build and return the ODBC connection string.
    
    Args:
        host (str): The hostname or IP address of the ODBC server.
        username (str): The username for authentication.
        password (str): The password for authentication.
        **kwargs: Optional parameters with defaults:
            driver_path (str): The file path to the ODBC driver.
            crypto_path (str): The file path to the cryptographic library.
            client (str): The client identifier.
            port (str): The port number as a string.
            language (str): The language setting.
            servicepath (str): The service path for ODBC service.
            trust_all (str): A flag indicating if all certificates are trusted.
            uid_type (str): The user ID type.
            typemap (str): The type mapping setting.
    
    Returns:
        str: The ODBC connection string built from the parameters.
    """

    defaults = {
        'driver_path': "/lib/x86_64-linux-gnu/ODBC_driver_for_ABAP.so",
        'crypto_path': "/lib/x86_64-linux-gnu/libsapcrypto.so",
        'client': "100",
        'port': "443",
        'language': "EN",
        'servicepath': "/sap/bc/sql/sql1/sap/S_PRIVILEGED",
        'trust_all': "true",
        'uid_type': "alias",
        'typemap': "native"
    }

    params = {**defaults, **kwargs}

    return (
        f"DRIVER={params['driver_path']};"
        f"CRYPTOLIBRARY={params['crypto_path']};"
        f"HOST={host};"
        f"PORT={params['port']};"
        f"UID={username};"
        f"PWD={password};"
        f"CLIENT={params['client']};"
        f"LANGUAGE={params['language']};"
        f"SERVICEPATH={params['servicepath']};"
        f"TrustAll={params['trust_all']};"
        f"UidType={params['uid_type']};"
        f"Typemap={params['typemap']}"
    )

def get_query(service_binding, entity):
    """
    Generate SQL query for the specified service binding and entity.
    
    Args:
        service_binding (str): The service binding path (e.g., "/LEGO/SDP_NEXUS_ODBC").
        entity (str): The entity name (e.g., "SubmittedCsp").
    
    Returns:
        str: The SQL query string.
    """
    return f'SELECT * FROM "{service_binding}"."{entity}"'


def format_size(size_bytes):
    """
    Format size in appropriate units (bytes, kB, MB, GB).
    
    Args:
        size_bytes (int): Size in bytes.
    
    Returns:
        tuple: (formatted_size, unit) where formatted_size is a float and unit is a string.
    """
    if size_bytes >= 1024 * 1024 * 1024:
        formatted_size = size_bytes / (1024 * 1024 * 1024)
        unit = "GB"
    elif size_bytes >= 1024 * 1024:
        formatted_size = size_bytes / (1024 * 1024)
        unit = "MB"
    elif size_bytes >= 1024:
        formatted_size = size_bytes / 1024
        unit = "kB"
    else:
        formatted_size = size_bytes
        unit = "bytes"

    return formatted_size, unit


# Read configuration from environment variables
HOST = os.getenv('HOST')
USERNAME = os.getenv('USERNAME')
PASSWORD = os.getenv('PASSWORD')
SERVICE_BINDING = os.getenv('SERVICE_BINDING')
ENTITY = os.getenv('ENTITY')

# Validate that all required environment variables are set
required_vars = ['HOST', 'USERNAME', 'PASSWORD', 'SERVICE_BINDING', 'ENTITY']
missing_vars = [var for var in required_vars if not os.getenv(var)]
if missing_vars:
    raise ValueError(f"Missing required environment variables: {', '.join(missing_vars)}")

connection_string = get_odbc_connection_string(
    host=HOST,
    username=USERNAME,
    password=PASSWORD
)

query = get_query(
    service_binding = SERVICE_BINDING, 
    entity = ENTITY
)

connection = pyodbc.connect(connection_string)
cursor = connection.cursor()

cursor.execute(query)
result = cursor.fetchall()

df = pd.DataFrame.from_records(result)
payload_bytes = df.to_csv(index=False).encode("utf-8")
csv_size_bytes = len(payload_bytes)

csv_size, size_unit = format_size(csv_size_bytes)
print(f"CSV size: {csv_size:.2f} {size_unit}")

cursor.close()
connection.close()