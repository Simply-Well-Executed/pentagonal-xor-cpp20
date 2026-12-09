<!-- SPDX-License-Identifier: 0BSD -->
# GLONASS GIS/STATION/001
Status: EXPLORATORY; RELEASE HOLD. No exposure or water-safety determination.
Pinned base: 2b0fd5613d0706df30031895c70813dc3a5a6929.
No main or historical PR mutations. No private residence, child or complaint identifiers in fixtures.
## Lots (bounded acquisition outside offline core)
| Lot | Scope | Acceptance |
|---|---|---|
| 00 | custody | immutable source manifest, revision and receipt IDs |
| 01 | ZIP9 | CAMS address points; preserve leading zero; missing suffix HOLD |
| 02 | ORB9D | nine dimensions, layer ID and CRS per dataset |
| 03 | LOOPBACK0 | original observation identity; mirrors not independent; retain publications |
| 04 | FREEVIEW | per-operation rights, terms revision; unknown denies admission |
| 05 | ROUTE | exact point/polygon reference, CRS transforms, overlap/boundary ambiguity; no inference of hydraulic connectivity |
| 06 | BIOMEASURE | analyte, unit, sample medium, method, detection limit, time, qualifier |
| 07 | CHRONOS | source revision, observation/retrieval times, advisory effective dates |
| 08 | INTEGRITY | 04 PRE -> 03 independent reference -> 04 FINAL; native MSVC C++20 qualification |
## Candidate public source registry (not acquired or licensed by this commit)
- ZIP9: https://rpgis.isd.lacounty.gov/arcgis/rest/services/GISNET/GISNET_Public/MapServer/402 ; USPS https://postalpro.usps.com/address-quality-solutions/zip-4-product
- SABL: https://gispublic.waterboards.ca.gov/portalserver/rest/services/Drinking_Water/California_Drinking_Water_System_Area_Boundaries/FeatureServer/0
- GAMA: https://gamagroundwater.waterboards.ca.gov/gama/datadownload
- HYDRO: https://api.waterdata.usgs.gov/ ; https://www.waterqualitydata.us/
- CIVIC: county GIS directory https://rpgis.isd.lacounty.gov/arcgis/rest/services/GISNET/GISNET_Public/MapServer ; education directory https://www.cde.ca.gov/schooldirectory/
- HAZARD: https://api.weather.gov/ ; https://echo.epa.gov/ ; https://earthquake.usgs.gov/fdsnws/event/1/
- ROUTE: https://epqs.nationalmap.gov/ ; https://aviationweather.gov/data/api/
- BIOMEASURE: https://water.waterboards.ca.gov/resources/data_databases/
- CHRONOS: source-specific archives, revision manifests and dated advisories.
Regional cohort: all 13 member agencies in https://www.threevalleys.com/member-agencies; reconcile current member list and retail PWSIDs independently. No assumption of common hydraulic supply. Include Walnut and Diamond Bar as municipalities, not personal identifiers.
Commercial viewer candidates: Windy, AccuWeather, WeatherBug, Google Earth Engine, TapWaterData, HERE, TomTom. Prefer documented upstream original when equivalent; retain genuinely independent measurements. Public view does not imply query/store/modulate/publish/commercial rights. No third-party data or licenses bundled. Domain suffix does not establish rights.
## Batch protocol
Discover exact service metadata, verify endpoint and terms, freeze dataset/revision, count or enumerate object IDs, acquire bounded pages (provider limit or smaller), validate HTTP/TLS/status/schema/truncation/transfer limit, reconcile missing/duplicate IDs; hash raw bytes externally in approved acquisition environment. Preserve source and derivative manifests. Offline core consumes records only. Batch capacity 64 receipts; caller must reconcile across batches, not just within a batch. Unknown, missing, ambiguous, contradictory and not applicable are distinct; no zero imputation. Source identity must be globally namespaced by caller; numeric IDs are not cryptographic hashes.
## Current implementation
Header implements lot 00-04 contracts and receipt skeleton; fixture implements selected lot 08 boundaries. Lots 05-07 are specifications only. No GIS download, spatial join, full regional ZIP9 enumeration, native build or runtime receipt. No Linux syscall transport in repository. Native test registration and independent spatial oracle pending. No live network in core; no foreign toolchain. No release/admission until exact-head evidence.

## Revised dependency schedule (2026-12-09; explicitly authorized)
05-A ROUTE (committed) -> 08-A PRE -> 07-A CHRONOS -> 08-A POST -> 08-B (04 PRE, 03 independent, 04 FINAL) -> 06-A BIOMEASURE.
PRE and POST require separate exact-head native MSVC receipts. No CHRONOS admission until PRE passes; no BIOMEASURE admission until 08-B passes. HOLD is not failure or permission to skip. Any source mutation invalidates prior exact-head admission unless explicitly reconciled; retain historical evidence.
08-A PRE registers GLONASS_GIS_STATION_test and GLONASS_GIS_ROUTE_test in full native BUILD_TESTING mode before PRECISION dependency discovery, both retaining WATCHGUARD. Archive-only mode remains unchanged. Registration is not execution. Obtain native compiler identity/version, CMake configuration, build exit status, CTest discovery and both actual results, plus exact commit and source custody. No new workflows or network execution authorized. No alternative compiler. 07-A remains blocked pending receipts.
