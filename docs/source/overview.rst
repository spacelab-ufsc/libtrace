********
Overview
********

libtrace records fault events on embedded systems, following the lifecycle of
automotive Diagnostic Trouble Codes (:term:`DTCs <DTC>`). It is agnostic to
the MCU, OS and memory technology: the application provides the storage access
functions and the platform hooks, and libtrace manages the layout, integrity
and lifecycle of the stored records.

Instances
=========

Every function receives a pointer to a library instance (:c:type:`ltr_t`),
which holds the configuration and the runtime state. There is no global state,
so several independent instances can run at the same time (for example, one
per memory device or per subsystem).

Data flow
=========

.. mermaid::

    flowchart LR
        cap["ltr_capture()<br/>monitor or ISR"] --> q[(RAM queue)]
        q --> proc["ltr_process()<br/>main loop or task"]
        proc --> mem[(Event memory)]
        mem --> rd["ltr_dump() / ltr_last()<br/>to ground"]

- :c:func:`ltr_capture` only touches RAM: it runs the :term:`debounce` and,
  when a :term:`DTC` is confirmed, queues a :term:`DTC record`. It is safe to
  call from an interrupt.
- :c:func:`ltr_process` is the only function that writes to the
  :term:`event memory`.
- :c:func:`ltr_dump` and :c:func:`ltr_last` read what is stored;
  :c:func:`ltr_clear` erases it once the ground has confirmed a dump.
