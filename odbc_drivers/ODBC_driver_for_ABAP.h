/* @(#) $Id: //bas/785_REL/src/krn/dbc2abap/ODBC_driver_for_ABAP.h#1 $ SAP */

//======================================================================
/// dbc2abap driver specific Types, Information Types,
/// Diagnostic Types, and Attributes
/// for more information about allowed ranges see
/// https://docs.microsoft.com/en-us/sql/odbc/reference/develop-app/driver-specific-data-types-descriptor-information-diagnostic?view=sql-server-ver15
//======================================================================

#ifndef DBC2ABAP_DRIVER_SPECIFIC_H
#define DBC2ABAP_DRIVER_SPECIFIC_H 1

#ifndef SAPTYPEB_H
 #include <cstdint>
 #include <cstddef>
#endif

#ifndef SQL_DRIVER_SQL_TYPE_BASE
  #define SQL_DRIVER_SQL_TYPE_BASE 16384
#endif
#ifndef SQL_DRIVER_DESCRIPTOR_BASE
  #define SQL_DRIVER_DESCRIPTOR_BASE (16384 + 1000)
#endif
#ifndef SQL_DRIVER_DIAGNOSTIC_BASE
  #define SQL_DRIVER_DIAGNOSTIC_BASE (16384 + 2000)
#endif
#ifndef SQL_DRIVER_INFO_TYPE_BASE
  #define SQL_DRIVER_INFO_TYPE_BASE (16384 + 3000)
#endif
#ifndef SQL_DRIVER_ENV_ATTR_BASE
  #define SQL_DRIVER_ENV_ATTR_BASE (16384 + 4000)
#endif
#ifndef SQL_DRIVER_CONNECT_ATTR_BASE
  #define SQL_DRIVER_CONNECT_ATTR_BASE (16384 + 5000)
#endif
#ifndef SQL_DRIVER_STATEMENT_ATTR_BASE
  #define SQL_DRIVER_STATEMENT_ATTR_BASE (16384 + 6000)
#endif

/* ================================================================== */
/* driver specific environment attributes                             */
/* SQLINTEGER range 0x00004000 	0x00007FFF                            */
/* ================================================================== */

/* -----------------------------------------------------------------  */
/* SQL_ATTR_TRACE_LEVEL_CALLBACK:                                     */
/* A pointer to a function of type DBC2ABAP_GET_TRACE_LEVEL_FP        */
/* defined by the application.                                        */
/* If available the ABAP ODBC driver will use this function           */
/* to retrieve the active trace level.                                */
/* -----------------------------------------------------------------  */
#define SQL_ATTR_TRACE_LEVEL_CALLBACK (SQL_DRIVER_ENV_ATTR_BASE+0)
#define SAP_ENV_ATTR_TRACE_LEVEL_CALLBACK SQL_ATTR_TRACE_LEVEL_CALLBACK

#ifdef SAPTYPEB_H
 typedef SAP_ULLONG (*DBC2ABAP_GET_TRACE_LEVEL)
   (const SAP_ULLONG topicId);
#else
  typedef uint64_t (*DBC2ABAP_GET_TRACE_LEVEL)
    (const uint64_t topicId);
#endif

enum dbc2abapTraceTopic
{
  dbc2abapTopic  = 0,
  RfcTopic       = 1,
  WebSocketTopic = 2,
};

/* -----------------------------------------------------------------  */
/* SQL_ATTR_TRACE_CALLBACK:                                           */
/* A pointer to a function of type DBC2ABAP_GET_TRACE_CALLBACK_FP     */
/* defined by the application.                                        */
/* If available and SAP_ENV_ATTR_TRACE_LEVEL_CALLBACK is also defined */
/* the ABAP ODBC driver will use this function for tracing.           */
/* -----------------------------------------------------------------  */
#define SQL_ATTR_TRACE_CALLBACK (SQL_DRIVER_ENV_ATTR_BASE+1)
#define SAP_ENV_ATTR_TRACE_CALLBACK SQL_ATTR_TRACE_CALLBACK

#ifdef SAPTYPEB_H
  typedef void (*DBC2ABAP_TRACE_CALLBACK)
    (const SAP_ULLONG  topicId,
     const SAP_ULLONG  traceLevel,
     const SAP_RAW*    filename,
     const SAP_INT     line,
     const SAP_RAW*    buf,
     const size_t      bufSize);
#else
  typedef void (*DBC2ABAP_TRACE_CALLBACK)
    (const uint64_t          topicId,
     const uint64_t          traceLevel,
     const unsigned char*    filename,
     const int               line,
     const unsigned char*    buf,
     const size_t            bufSize);
#endif

enum dbc2abapTraceLevel
{
    DBC2ABAP_TRACE_NONE    = 0, // trace off
    DBC2ABAP_TRACE_ERROR   = 1, // errors
    DBC2ABAP_TRACE_WARNING = 2, // errors + warnings
    DBC2ABAP_TRACE_INFO    = 3, // function calls no input/output data
    DBC2ABAP_TRACE_DEBUG   = 4, // full trace
};

/* -----------------------------------------------------------------  */
/* SQL_ATTR_SAP_VERSION_INFO:                                         */
/* A string value including kernel level and patch level information  */
/* of ODBC driver                                                     */
/* -----------------------------------------------------------------  */
#define SQL_ATTR_SAP_VERSION_INFO (SQL_DRIVER_ENV_ATTR_BASE+2)

/* ================================================================== */
/* driver specific connection attributes                              */
/* SQLINTEGER range 0x00004000 	0x00007FFF                            */
/* ================================================================== */

/* -----------------------------------------------------------------  */
/* SQL_ATTR_TYPE_MAPPING:                                             */
/* An SQLUINTEGER value specifying the type mapping from DDIC to ODBC */
/* types performed by the driver. This attribute can only be set      */
/* before the connection is opened.                                   */
/*                                                                    */
/* possible values:                                                   */
/*                                                                    */
/* SQL_ATTR_MAPPING_NON_ABAP:                                         */
/* type mapping is performed for an non ABAP application to make      */
/* DDIC types easily understandable. E.g. DDIC_DATN -> SQL_DATE       */
/* With this type mapping a virtual table created via SDA             */
/* will not have the same data types as the corresponding ABAP table. */
/*                                                                    */
/* SQL_ATTR_MAPPING_ABAP:                                             */
/* type mapping is performed for an ABAP application.                 */
/* e.g. DDIC_DATN -> SQL_WCHAR                                        */
/* With this type mapping a virtual table created via SDA             */
/* will have the same data types as the corresponding ABAP table.     */
/* This type mapping may be used for replication purposes.            */
/* -----------------------------------------------------------------  */
#define SQL_ATTR_TYPE_MAPPING (SQL_DRIVER_CONNECT_ATTR_BASE+0)
#define SQL_ATTR_MAPPING_NON_ABAP 0
#define SQL_ATTR_MAPPING_ABAP     1

/* -----------------------------------------------------------------  */
/* SQL_ATTR_SAP_BASIS_RELEASE (string)                                */
/* backend SAP basis release                                          */
/* -----------------------------------------------------------------  */
#define SQL_ATTR_SAP_BASIS_RELEASE (SQL_DRIVER_CONNECT_ATTR_BASE+1)

/* -----------------------------------------------------------------  */
/* SQL_ATTR_SAP_BASIS_SP (SQLSMALLINT)                                */
/* backend SAP basis support package                                  */
/* -----------------------------------------------------------------  */
#define SQL_ATTR_SAP_BASIS_SP (SQL_DRIVER_CONNECT_ATTR_BASE+2)

/* -----------------------------------------------------------------  */
/* SQL_ATTR_SAP_KERNEL_RELEASE (string)                               */
/* backend SAP kernel release                                         */
/* -----------------------------------------------------------------  */
#define SQL_ATTR_SAP_KERNEL_RELEASE (SQL_DRIVER_CONNECT_ATTR_BASE+3)

/* -----------------------------------------------------------------  */
/* SQL_ATTR_SAP_KERNEL_PL (SQLSMALLINT)                               */
/* backend SAP kernel patch level                                     */
/* -----------------------------------------------------------------  */
#define SQL_ATTR_SAP_KERNEL_PL (SQL_DRIVER_CONNECT_ATTR_BASE+4)

/* -----------------------------------------------------------------  */
/* SQL_ATTR_SAP_DBSL_RELEASE (string)                                 */
/* backend SAP kernel release                                         */
/* -----------------------------------------------------------------  */
#define SQL_ATTR_SAP_DBSL_RELEASE (SQL_DRIVER_CONNECT_ATTR_BASE+5)

/* -----------------------------------------------------------------  */
/* SQL_ATTR_SAP_DBSL_PL (SQLSMALLINT)                                 */
/* backend SAP kernel patch level                                     */
/* -----------------------------------------------------------------  */
#define SQL_ATTR_SAP_DBSL_PL (SQL_DRIVER_CONNECT_ATTR_BASE+6)

/* -----------------------------------------------------------------  */
/* SQL_ATTR_SAP_DB_RELEASE (string)                                   */
/* backend SAP kernel release                                         */
/* -----------------------------------------------------------------  */
#define SQL_ATTR_SAP_DB_RELEASE (SQL_DRIVER_CONNECT_ATTR_BASE+7)

/* -----------------------------------------------------------------  */
/* SQL_ATTR_SAP_DB_CLIENT_RELEASE (string)                            */
/* backend SAP kernel release                                         */
/* -----------------------------------------------------------------  */
#define SQL_ATTR_SAP_DB_CLIENT_RELEASE (SQL_DRIVER_CONNECT_ATTR_BASE+8)

/* -----------------------------------------------------------------  */
/* SQL_ATTR_PEM_CERTIFICATE (raw string)                              */
/* in memory certificate to allow connection with in memory PSE       */
/* -----------------------------------------------------------------  */
#define SQL_ATTR_PEM_CERTIFICATE (SQL_DRIVER_CONNECT_ATTR_BASE+9)

/* -----------------------------------------------------------------  */
/* SQL_ATTR_LOAD_CRYPTO_LIB (string)                                  */
/* trigger load of the crypto lib from given path                     */
/* -----------------------------------------------------------------  */
#define SQL_ATTR_LOAD_CRYPTO_LIB (SQL_DRIVER_CONNECT_ATTR_BASE+10)

/* -----------------------------------------------------------------  */
/* SQL_ATTR_TRACE_FLUSH:                                              */
/* An SQLUINTEGER value (SQL_TRUE or SQL_FALSE)                       */
/* If SQL_TRUE trace records are flushed immediatelly.                */
/* Due to higher perf overhead this should be used only if needed.    */
/* -----------------------------------------------------------------  */
#define SQL_ATTR_TRACE_FLUSH      (SQL_DRIVER_CONNECT_ATTR_BASE+11)

/* -----------------------------------------------------------------  */
/* SQL_ATTR_TRACE_PATHNAME (string)                                   */
/* the path where trace files are written. If set, a connection       */
/* specific trace file name will be generated                         */
/* -----------------------------------------------------------------  */
#define SQL_ATTR_TRACE_PATHNAME (SQL_DRIVER_CONNECT_ATTR_BASE+12)


/* ================================================================== */
/* driver specific statement attributes                               */
/* SQLINTEGER range 0x00004000 	0x00007FFF                            */
/* ================================================================== */

/* -----------------------------------------------------------------  */
/* SQL_ATTR_FETCH_BLOCK_SIZE:                                         */
/* An SQLUINTEGER value specifying the number of rows to be returned  */
/* by the server in one block when fetching a result set.             */
/* For large result sets that are completly fetched this may improve  */
/* performance. On the other hand this may require more memory on the */
/* ABAP application server and it will also take a longer time for    */
/* the ODBC application to receive the first block of data            */
/* A value of 0 is the default block size and the ABAP server decides */
/* automatically about the number of rows returned in one block       */
/* -----------------------------------------------------------------  */
#define SQL_ATTR_FETCH_BLOCK_SIZE (SQL_DRIVER_STATEMENT_ATTR_BASE+0)

/* ================================================================== */
/* driver specific ODBC SQL types                                     */
/* ================================================================== */

/* -----------------------------------------------------------------  */
/* odbc DECFLOAT type for DECFLOAT16 and DECFLOAT34 data              */
/* definition is in sync with DB2 definition                          */
/* ------------------------------------------------------------------ */
#define  SQL_DECFLOAT (-360)

/* ================================================================== */
/* driver specific descriptor fields                                  */
/* SQLINTEGER range 0x00004000 	0x00007FFF                            */
/* ================================================================== */

/* -----------------------------------------------------------------  */
/* SQL_DESC_DDIC_DATATYPE:                                            */
/* An SQLSMALLINT value containing the DDIC DATATYPE ID               */
/* -----------------------------------------------------------------  */
#define SQL_DESC_DDIC_DATATYPE (SQL_DRIVER_DESCRIPTOR_BASE+0)

#endif
