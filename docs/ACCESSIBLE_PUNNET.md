# Accessible Punnett laboratory

Status: EXPLORATORY; RELEASE=HOLD.

This change adds an offline XHTML 1.0 Strict teaching surface and a C++20 provenance model for a simple Mendelian 2 by 2 Punnett square.

## Purpose

The canonical example is Aa by Aa. The four route-preserving assortments are AA, Aa, aA and aa. Aa and aA are the same unordered single-locus genotype for this example, while display order retains the two gamete routes.

A Punnett square predicts possible allele combinations under its assumptions. It does not identify a biological parent. Candidate parentage scenarios are kept separate and UNKNOWN remains UNKNOWN.

## Accessibility

The XHTML page provides semantic headings, table headers, a full linear text equivalent, direct section links, previous/next cell links, descriptive status text, relative text sizing, and no color-only, audio-only, pointer-only, drag-only, timed, gaze, or JavaScript interaction.

The repository accessibility policy remains authoritative. Source structure is evidence, not certification. Formal XHTML DTD validation and screen-reader, keyboard-only, high-contrast, switch, voice, eye-control, zoom/reflow and browser qualification were not executed by this connector session.

## Files

- `accessible_genetics/index.xhtml`: XHTML 1.0 Strict learning page.
- `shared/ACCESSIBLE_PUNNET.hpp`: C++20 assortment, provenance and accessibility invariants.

## Scientific boundary

Ordinary fertilization is modeled as one sperm gamete plus one ovum gamete. Multiple possible sperm sources are separate candidate scenarios; their genomes are not blended into a synthetic sperm contributor. Exceptional biological phenomena are outside this introductory Mendelian model.

## Release evidence

Authored only. Native MSVC/CTest and formal XHTML/assistive-technology validation remain NOT_TESTED.
