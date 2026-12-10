# Memory Hierarchy Measurement Report

> Replace this outline with your own analysis of the actual measurements committed under `data/`. Target length: **1,500–2,500 words**, as specified by the course guide. Do not invent results or copy example numbers.

## 1. Introduction

Describe the goal of measuring memory behavior across x86-64 Linux, ARM64 Linux, and Apple Silicon. State the questions the experiment is intended to answer.

## 2. Methodology

Describe the hardware/runner environments, benchmark approach, working-set sweep, stride sweep, timing procedure, repetitions, and any relevant controls. Explain how you handled warm-up and noisy measurements.

## 3. Results by architecture

### 3.1 x86-64 Linux

Insert observations based on the committed x86-64 runs. Identify the visible transitions/plateaus and their spread.

### 3.2 ARM64 Linux

Insert observations based on the committed ARM64 runs. Identify the visible transitions/plateaus and their spread.

### 3.3 Apple Silicon

Insert observations based on the committed Apple Silicon runs. Identify the visible transitions/plateaus and their spread.

## 4. Cross-architecture comparison

Compare the measured curves. Discuss at least two architecture differences that are supported by the collected evidence. Distinguish direct observations from explanations or hypotheses.

## 5. Average Memory Access Time (AMAT)

Show the AMAT calculation using the measured latencies and the hit-rate assumption specified by the assignment. Define every input and show the calculation. Do not substitute external or guessed latency values for measured values.

## 6. Limitations and sources of uncertainty

Discuss shared-runner variability, measurement overhead, compiler effects, environmental differences, and any limitations visible in the data.

## 7. Conclusion

Summarize what the experiment demonstrates and what cannot be concluded from the measurements.

## Figure

After the analysis workflow generates the plot, include it here:

![Architecture comparison](site/plots/comparison.png)

## Run provenance

List the timestamps and commit hashes for the actual runs used in this report. Retain records for all runs as required by the course guide.
