****************
Glossary (draft)
****************

.. glossary::
   :sorted:

   DTC
      Diagnostic Trouble Code. An ID for one fault condition (e.g.
      ``DTC_BATT_UNDERVOLT``). Each DTC has a static descriptor in the DTC
      frame table.

   DTC Frame
     Each unique DTC ID has its associate frame. This represent the header data of the DTC,
     as well as the memory region from where DTC data will be retrieved when :c:func:`ltr_capture` is called;
     See :doc:`api`.


   Report
      The application checks a condition and reports ``LTR_FAILED`` or
      ``LTR_PASSED`` for a :term:`DTC`.

   Debounce
      The filter that turns raw reports into a decision. A :term:`DTC` is
      confirmed only after enough failures in a row (counter-based) or after
      failing for long enough (time-based). A ``LTR_PASSED`` report resets the
      debounce.

   DTC status
      Per-DTC state kept in RAM: *active* (failing right now), *confirmed*
      (passed the :term:`debounce`) and an occurrence counter.

   Freeze frame
      A copy of selected variables taken at the moment a :term:`DTC` is
      confirmed.

   Event memory
      The non-volatile region where :term:`DTC records <DTC record>` are
      stored in memory. See :doc:`storage`.

   DTC record
      A fixed-size entry in the :term:`event memory`. See :doc:`packet`.

   Critical section
      Code that runs with interrupts masked so it cannot be preempted. libtrace
      uses one in :c:func:`ltr_capture`; see :ref:`platform-lock`.

   Block
      The unit in which the :term:`event memory` is reclaimed when it is
      full. See :ref:`storage-blocks`.
   
   Media
      Non-volatile memory that will be used to store the :term:`DTC records <DTC record>`.
