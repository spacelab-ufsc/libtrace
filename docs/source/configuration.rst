*********************
Configuration (draft)
*********************

libtrace is configured in two places:

- **At build time**, ``ltr_config.h`` defines macros that configure compile-time settings, 
  so libtrace needs no heap allocation.
- **At run time**, :c:type:`ltr_config_t` lets the user define runtime settings by populating the
  fields of this struct and passing it to ltr_init() when initializing the library. It contains any configurations that may differ 
  between instances (such as :ref:`full policy <storage-full-policy>`).

The critical section is not configured at all, as the necessary function to mask the interrupts of a 
specific architecture is build into the library and automatically chosen depending on the compile configuration; see :ref:`platform-lock`.

Compile-time settings
=====================

Defaults are defined in ``ltr_config.h`` and can be overridden by a user file
passed with ``-DLTR_CONFIG_FILE="my_ltr_config.h"``.

.. list-table::
   :header-rows: 1
   :widths: 30 70

   * - Macro
     - Purpose
   * - ``LTR_MAX_DTCS``
     - Maximum number of distinct DTC IDs (each ID has its own :term:`Freeze Frame` region)
   * - ``LTR_MAX_DTC_PER_ID``
     - Maximum number of entries with a specific DTC ID
   * - ``LTR_QUEUE_DEPTH``
     - RAM queue size (records waiting for :c:func:`ltr_process`)
   * - ``LTR_FREEZE_FRAME_MAX``
     - Maximum :term:`freeze frame` size in bytes
   * - ``LTR_TIMESTAMP_T``
     - Type of :c:type:`ltr_timestamp_t`, stored in every record. Defaults
       to ``uint32_t``

.. _platform-lock:

Platform lock
=============

:c:func:`ltr_capture` can be called from several tasks and from interrupts.
The short section that updates the debounce state and copies the
:term:`freeze frame` into the RAM queue runs inside a :term:`critical
section`, so a reporter is never preempted halfway through and no variable is
copied while it is being changed.

libtrace provides the critical section itself, in ``src/platform/lock.h``,
as two internal functions:

.. code-block:: c

   void LTr_lock(void);    /* save the interrupt state, mask interrupts */
   void LTr_unlock(void);  /* restore the saved interrupt state */

The implementation is picked at compile time from the compiler's
predefined macros:

.. list-table::
   :header-rows: 1
   :widths: 25 30 45

   * - Target
     - Selected when
     - Implementation
   * - Arm Cortex-M
     - ``__ARM_ARCH_PROFILE == 'M'``
     - ``src/platform/arm/arm_lock.h``: reads ``PRIMASK``, then ``cpsid i``.
       Unlock writes the saved ``PRIMASK`` back.
   * - RISC-V
     - ``__riscv``
     - ``src/platform/riscv/riscv_lock.h``: ``csrrci`` clears
       ``mstatus.MIE`` (bit 3) and returns the old ``mstatus``. Unlock sets
       ``MIE`` again only if it was set before.
   * - Anything else (host)
     - none of the above
     - Empty functions, so the library and its unit tests build and run on a
       PC.

No configuration is needed and there are no ``lock``/``unlock`` hooks in
:c:type:`ltr_config_t`. Things to know when porting:

.. I dont really know if this is a problem, so we can remove this section if necessary :)
- **When using libtrace in a RTOS application,**    
  the use of syncronization tools (such as semaphores and mutexes)
  are recomended to avoid corrupting dtc record data.
- **All maskable interrupts are blocked** while the lock is held, including
  ones unrelated to libtrace, and with them the RTOS scheduler. libtrace keeps
  the section short (a debounce update and a copy of at most
  ``LTR_FREEZE_FRAME_MAX`` bytes), but a large freeze frame adds directly to
  interrupt latency. NMI and HardFault (Arm) and non-maskable traps (RISC-V)
  are not blocked.
- **Single core only.** Masking interrupts does not stop another core. On a
  multi-core MCU, call libtrace from one core.
- **Restores, never forces.** Unlock puts back the state saved by lock, so
  calling :c:func:`ltr_capture` with interrupts already disabled leaves them
  disabled.
- **Not nestable.** The saved state is a single variable, so
  ``LTr_lock`` must not be called again before ``LTr_unlock``. libtrace never
  does this internally.
- **RISC-V machine mode only.** ``mstatus`` is a machine-mode register;
  code running in supervisor or user mode traps on it.
- **Other architectures get no protection.** An MCU that is neither
  Cortex-M nor RISC-V (MSP430, AVR, Cortex-A/R, Xtensa) silently gets the
  empty host version. Only call libtrace from one context there.

.. todo::

   **FIXME (platform lock):** issues found in the current implementation:

   - ``arm_lock.h``: ``LTr_unlock`` uses ``mrs primask, %0``, which reads a
     register; restoring needs ``msr primask, %0``. As written it does not
     assemble.
   - The functions and the saved-state variables (``primask``,
     ``mstatus``) are defined, not declared, in headers and are not
     ``static``. Including ``lock.h`` from a second source file gives
     multiple-definition link errors, and the global names can clash with
     the application (or with CMSIS ``__get_PRIMASK`` helpers). Make them
     ``static inline`` and return the saved state from ``LTr_lock`` (e.g.
     ``uint32_t key = LTr_lock(); ... LTr_unlock(key);``), which also makes
     the lock nestable.
   - The unsupported-architecture case falls back silently; the
     ``#error "Unsupported architecture"`` is commented out. Consider
     keeping the no-op only for an explicit host or test build (e.g.
     ``-DLTR_PLATFORM_HOST``) and failing otherwise.
   - Applications under an RTOS may prefer the RTOS critical section
     (``taskENTER_CRITICAL``) or a priority threshold (``BASEPRI`` on
     Cortex-M3 and up) that keeps high-priority interrupts running. The
     previous design allowed this through optional ``lock``/``unlock``
     hooks in :c:type:`ltr_config_t`. Decide whether to offer an override,
     e.g. a ``LTR_PLATFORM_LOCK_FILE`` macro.
