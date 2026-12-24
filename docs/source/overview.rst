********
Overview
********

libtrace records fault events on embedded systems, following the lifecycle of
automotive Diagnostic Trouble Codes (:term:`DTCs <DTC>`). It is agnostic to
the MCU, OS and memory technology, therefore all function hooks related to memory access and
other direct interfaces with the hardware are provided by the user application, while 
libtrace manages the layout, integrity and lifecycle of the stored records.

Instances
=========

Every function receives a pointer to a library instance (:c:type:`ltr_t`),
which holds the configuration and the runtime state. There is no global state,
so several independent instances can run at the same time (for example, one
per memory device or per subsystem).

Data flow
=========

The diagram below is the standard routine for using libtrace: the chain of
events, left to right, from a fault being reported to its record reaching the
ground.

.. mermaid::

    ---
    config:
      themeCSS: "marker path.arrowMarkerPath { transform: scale(0.6); transform-origin: 10px 5px; }"
    ---
    block-beta
        columns 1
        block:os
            columns 9
            osL["OS"] taskA["Task A"] taskB["Task B"] isr["ISR"] space space loop["Main loop"] space tele["Telemetry<br/>task"]
        end
        block:lib
            columns 9
            libL["libtrace"] cap1["ltr_capture()"] cap2["ltr_capture()"] cap3["ltr_capture()"] space space proc["ltr_process()"] space dump["ltr_dump()"]
        end
        block:st
            columns 9
            stL["Memory"] space space space conf["DTC status<br/>in RAM"] queue["Record queued<br/>in RAM"] space stored["Record in<br/>event memory"] space
        end

        taskA --> cap1
        taskB --> cap2
        isr --> cap3
        loop --> proc
        tele --> dump
        cap1 --> conf
        cap2 --> conf
        cap3 --> conf
        conf --> queue
        queue --> proc
        proc --> stored
        stored --> dump

        classDef lane fill:#f6f6f6,stroke:#e0e0e0
        classDef title fill:none,stroke:none,font-weight:bold
        classDef caller fill:#e6e6e6,stroke:#9a9a9a,color:#555555
        classDef memory fill:#e8f0ff,stroke:#9db3e0
        class os,lib,st lane
        class osL,libL,stL title
        class taskA,taskB,isr,loop,tele caller
        class conf,queue,stored memory

.. todo::

   **FIXME (memory lane):** the Memory lane is a first sketch. To design:
   how the DTC status, the RAM queue and the event memory relate (one record
   per confirmation, or status updates too), where healing update records and
   housekeeping stats appear in the timeline, and whether ``ltr_last()`` and
   ``ltr_clear()`` belong in the diagram.

- :c:func:`ltr_capture` can be called any number of times, by any number of
  tasks and interrupts, each reporting its own :term:`DTCs <DTC>`. It only
  touches RAM: it runs the :term:`debounce` and, when a DTC is confirmed,
  queues a :term:`DTC record`. Concurrent calls are serialized by the
  :ref:`platform lock <platform-lock>`, which masks interrupts.
- :c:func:`ltr_process` runs later, from a single task or the main loop, and
  writes every queued record to the :term:`event memory` in one pass. It is
  the only function that writes there, so slow storage never delays a
  reporter.
- :c:func:`ltr_dump` and :c:func:`ltr_last` read what is stored;
  :c:func:`ltr_clear` erases it once the ground has confirmed a dump.
