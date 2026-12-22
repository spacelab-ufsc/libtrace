****************
Packet Structure
****************

DTC record
==========

Each :term:`DTC record` is a fixed-size entry in the :term:`event memory`:

``seq | dtc_id | timestamp | occurrences | freeze frame | crc``

``seq``
   Sequence number. The highest valid one marks the head after a reboot.
``dtc_id``
   The :term:`DTC` this record belongs to.
``timestamp``
   Value of the ``timestamp()`` hook when the DTC was confirmed.
``occurrences``
   Number of failures seen while the DTC stayed confirmed.
``freeze frame``
   Copy of the variables in the :term:`freeze frame` table.
``crc``
   Checksum. Records that fail it are skipped at :c:func:`ltr_init`.

Field widths are not final.

Layout
======


.. mermaid::
   
    --- 
    config:
      packet:
        showBits: true
        bitOrder: descending
    ---
    packet
    0-15: "Header"
    16-64: "Body"
    
Example
=======

Reference layout to follow, based on the IPv4 header: fixed-size fields
packed into 32-bit words, followed by the variable-size parts.

.. mermaid::

    packet
    title IPv4 Packet Structure
    0-3: "Version"
    4-7: "IHL"
    8-15: "Type of Service"
    16-31: "Total Length (bytes)"
    32-47: "Identification"
    48-50: "Flags"
    51-63: "Fragment Offset"
    64-71: "Time to Live"
    72-79: "Protocol"
    80-95: "Header Checksum"
    96-127: "Source Address"
    128-159: "Destination Address"
    160-191: "Options (if any)"
    192-223: "Payload"
