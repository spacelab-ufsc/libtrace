*******
Storage
*******

The :term:`event memory` can live on any medium the application can read and
write: external FRAM, EEPROM, a dedicated flash region, or an SD card.
libtrace never accesses memory directly, only through the I/O functions given
in :c:type:`ltr_config_t`.

.. _storage-blocks:

Blocks
======

A :term:`block` is the unit in which the event memory is reclaimed when it is
full. On flash it matches the erase sector; on byte-writable memories (FRAM,
EEPROM) it is a logical size chosen by the user.

- ``block_size`` must divide ``mem_size``, and at least 2 blocks are
  required, so one can be reclaimed while the other keeps its records.
- Records are padded to ``write_unit`` (the smallest programmable unit: ``1``
  for FRAM and EEPROM, e.g. ``8`` or ``16`` for some flash devices) and never
  cross a block boundary.

Erasing
=======

The ``erase`` function is optional. Set it to ``NULL`` for memories that can
be overwritten in place (FRAM, EEPROM): libtrace then invalidates old records
by overwriting them.

Records are append-only on every memory type. When a :term:`DTC` heals, a
small update record with the final occurrence count is written instead of
changing the original record.

.. _storage-full-policy:

When the memory is full
=======================

``full_policy`` in :c:type:`ltr_config_t` chooses what happens:

``LTR_OVERWRITE_OLDEST``
   Reclaim the oldest block, which removes several records at once.

``LTR_KEEP_FIRST``
   Stop writing, keeping the first faults (often the root cause).

Recovery after a reboot
=======================

:c:func:`ltr_init` scans the event memory: it finds the record with the
highest ``seq`` to restore the head (where the next record goes), and checks
every CRC so a record half-written during a power loss is skipped.
