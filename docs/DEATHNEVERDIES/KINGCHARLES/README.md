<!-- SPDX-License-Identifier: 0BSD -->
# KINGCHARLES
Free educational DLC for DEATHNEVERDIES. Independent project; no royal, IMF or university endorsement.
Supported basket sizes: 16, 24, 32; separate five-currency IMF reference.
Canonical ordered registry: USD EUR CNY JPY GBP SGD INR CAD AUD CHF KRW BRL MXN IDR SAR ZAR THB MYR VND PHP NZD SEK NOK PLN DKK AED TRY ILS CLP COP PEN CZK.
PPP GDP weights = GDP_i / sum GDP. Blend with official 2022 SDR reference weights (4338,2931,1228,759,744 basis points; zero for other currencies). Use disjoint currency areas, same observation vintage and international-dollar units. Aggregate euro area once, never count member GDP again. Currency areas with shared or substituted currencies require explicit territorial scope. No fabricated GDP values; missing data HOLD. Market FX governs settlement, not PPP. Official SDR daily valuation uses fixed currency quantities, not this experimental blended basket.
Sources for independent verification: https://www.imf.org/en/Topics/special-drawing-right ; https://data.worldbank.org/indicator/NY.GDP.MKTP.PP.CD ; https://www.mas.gov.sg/monetary-policy ; https://scholar.google.com/scholar?q=Singapore+university+economics+purchasing+power+parity+currency+basket . Academic replication and numeric snapshots pending.
Use offline exact rational C++20, no network imports. Native compilation and attribution reconciliation pending. The registry is a selected experimental universe, not comprehensive world coverage. Currency concentration and correlated exposures require independent tests.
