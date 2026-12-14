# stresss

A research environment for observing computational systems across changing conditions of existence. It reports observations, not application scores, certification, or universal fitness claims.

## Founding constraints

- A resource is absent from the subject's environment unless explicitly supplied. The outer executor's resources are distinct from the subject's resources.
- Model state transitions are independent of host wall-clock time, scheduling and microarchitecture. Physical timing and microarchitectural effects are separate experimental dimensions, not assumed away in physical measurements.
- Distinguish physical experiments, executable simulations and theoretical models. Never substitute one class of evidence for another.
- Interventions are composable, ordered and potentially noncommutative. Recovery and augmentation are interventions too.
- Subject, experimenter, observer and containment boundary are distinct roles. An experimenter may itself become a subject in a nested experiment.
- Declare trust, observation and containment boundaries. Loss of observation is not proof of loss of functionality.
- The system evolves through explicit research, review and versioned changes, not unattended self-modification.
- No implicit host filesystem, network, devices, credentials or privileges for the subject. Real execution requires a separately established containment boundary, resource budgets and external termination.
- Manual launch and explicit resource grants; no background services, hidden configuration changes or automatic restarts.
- Preserve exact inputs, intervention histories, provenance, raw observations and limits of coverage. Hashes establish artifact identity, not correctness.

## Initial scope

S000 specifies a deliberately tiny transition system and examines resource presence, ordered interventions, and repeatability. It is not a production sandbox or an arbitrary binary executor. C11 is a provisional reference implementation language, not an architectural commitment.

Later work will investigate independent implementations, platform adapters, isolation, explicit time, observer failures, nesting, instruction semantics, and compositional exploration. Absolute completeness for unrestricted programs is not claimed.

See the S000 experiment for its exact model and observations when available.
