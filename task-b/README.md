# Task B: Threat Modelling (STRIDE)

This folder holds the threat model for an e-commerce website.
I made it with OWASP Threat Dragon (desktop v2.6.2), using STRIDE.

## Files

| File | What it is | How to open it |
|---|---|---|
| `e-comm.json` | The Threat Dragon model: both diagrams and all threats | Threat Dragon → Open an existing threat model |
| `e-comm.pdf` | The report exported from Threat Dragon (14 pages) | Any PDF reader |
| `7021SCN-W2-DFD-tables.xlsx` | My working tables: elements, data flows, threats with severity and mitigation | Excel |

The JSON file is the source of truth. The PDF and the tables come from it.

## The System

The system is the e-commerce website from the Week 2 Threat Modelling lab.
I added three assumptions to make the system complete:

- An **Admin** manages products, refunds and user accounts.
- Card payments go to an external **Payment Provider**. The site does not store card numbers.
- Orders are delivered by an external **Shipping Provider**.

## Diagrams

| Diagram | Contents |
|---|---|
| Level 0 | 1 process (the whole website), 5 external entities, 10 data flows, 4 trust boundaries |
| Level 1 | 5 processes (1.0 to 5.0), 5 data stores (D1 to D5), 5 external entities, 25 data flows, 5 trust boundaries |

Level 1 processes: 1.0 Manage accounts, 2.0 Search products, 3.0 Checkout, 4.0 Handle refunds, 5.0 Admin Management.
Data stores: D1 Users, D2 Products, D3 Orders, D4 Refunds, D5 Baskets.

## Threats

The Level 1 diagram has **26 threats** (T1 to T26).
I placed them with STRIDE-per-element, as Threat Dragon does:
actors get S and R, data flows and data stores get T, I and D, and processes can get all six.

| STRIDE category | Threats |
|---|---|
| Spoofing | 6 |
| Tampering | 6 |
| Repudiation | 3 |
| Information disclosure | 7 |
| Denial of service | 2 |
| Elevation of privilege | 2 |

Severity: 13 High, 9 Medium, 4 Low.

## Secure Requirements

Each threat has one requirement that mitigates it. The same text is in the model and the PDF report.

| ID | Threat | STRIDE | Element | Severity | Secure requirement |
|---|---|---|---|---|---|
| T1 | Password guessing | Spoofing | 1.0 Manage accounts | High | Limit failed logins and lock the account for a short time; set strong password rules; offer multi-factor authentication (MFA) |
| T2 | SQL injection in account forms | Tampering | Registration details | High | Use parameterised queries for every SQL statement; validate input length and type |
| T3 | Readable passwords in the database | Information disclosure | D1 Users | High | Store only a salted hash of each password (bcrypt); never store or log real passwords |
| T4 | Session cookie stolen or changed | Spoofing | 1.0 Manage accounts | Medium | Use a signed server session; set HttpOnly, Secure and SameSite on the cookie; make a new session at login; end it after a time limit and at logout |
| T5 | Login details read on the network | Information disclosure | Login & account changes | High | Use HTTPS (TLS) for every page; turn on HSTS |
| T6 | User denies an account change | Repudiation | 1.0 Manage accounts | Low | Log every account change with user ID and time; email the user after a change |
| T7 | SQL injection in the search box | Tampering | Search | High | Use parameterised queries; limit the length of search terms |
| T8 | Reflected XSS in search results | Tampering | Search | Medium | Escape all output (template auto-escaping); add a Content Security Policy (CSP) |
| T9 | Search flooding | Denial of service | 2.0 Search products | Medium | Rate limit requests per user or IP; limit results per page |
| T10 | Card details read on the network | Information disclosure | Checkout | High | Use HTTPS (TLS) on all checkout pages; turn on HSTS |
| T11 | Price changed in the browser | Tampering | Checkout | High | Read every price from D2 on the server; ignore prices sent by the browser |
| T12 | Card numbers kept in the database | Information disclosure | D3 Orders | High | Do not store card numbers; send them straight to the Payment Provider and keep only its payment reference |
| T13 | Fake payment approval | Spoofing | Payment Provider | High | Check the signature on the provider's message; confirm the payment with the provider before marking the order paid |
| T14 | Order placed by another site (CSRF) | Spoofing | 3.0 Checkout | Medium | Add a CSRF token to every form that changes data; set SameSite on the session cookie |
| T15 | Changing another user's basket | Tampering | Basket items | Medium | Link each basket to the session on the server; check the owner on every request |
| T16 | Customer denies an order | Repudiation | 3.0 Checkout | Medium | Log each order with time and user or session; send an order confirmation email; keep the payment reference |
| T17 | Too much data sent to the shipper | Information disclosure | Shipping request | Low | Send only name, address and items; use HTTPS for the shipping API |
| T18 | Fake tracking update | Spoofing | Shipping Provider | Low | Accept updates only with the shipper's API key or signature over HTTPS |
| T19 | Refund for another user's order | Elevation of privilege | 4.0 Handle refunds | High | Check on the server that the order belongs to the logged-in user |
| T20 | Normal user opens admin pages | Elevation of privilege | 5.0 Admin Management | High | Check the admin role on the server on every admin route; deny by default |
| T21 | Admin account taken over | Spoofing | Admin | High | Require MFA for admins; strong passwords; lock after failed logins; allow admin login only from the company network or VPN |
| T22 | Product deleted by another site (CSRF) | Tampering | Product changes | High | Use POST for every change; add a CSRF token; ask the admin to confirm deletes |
| T23 | Admin denies a change | Repudiation | 5.0 Admin Management | Medium | Keep an audit log of admin actions (admin ID, time, old and new values); only allow adding to the log, not editing |
| T24 | Admin reports show too much data | Information disclosure | Admin | Medium | Show only the fields each task needs; mask personal data; use HTTPS |
| T25 | Database copied | Information disclosure | D1 Users | Medium | Allow database access only from the app server; use a database account with least privilege; encrypt backups; keep database files out of Git |
| T26 | Database not available | Denial of service | D1 Users | Low | Take regular backups; monitor the database; limit connections |

## What "Mitigated" Means

Every threat has the status **Mitigated**.
This means the mitigation is written into the design. It is not built yet, because Task B is a design task.

## Impact and the SDLC

### Impact of the High threats

The model has 13 High threats. Their impact falls into three groups.

| Impact | Threats | What it means for the shop |
|---|---|---|
| Customer data exposed | T3, T5, T10, T12 | Passwords or card details are read. Customers lose money and trust in the shop |
| Data or money changed | T2, T7, T11, T13, T22 | An attacker changes the database, a price or a payment status. The shop loses money or ships goods that were not paid for |
| Wrong person gets access | T1, T19, T20, T21 | An attacker acts as a customer or as an admin. This can lead to refunds, deleted products or account takeover |

### How the model fits the SDLC

Threat modelling is a design activity. It happens before the code is written. Each secure requirement then follows the Software Development Life Cycle (SDLC).

| SDLC phase | What this model gives |
|---|---|
| Design | 26 threats and 26 secure requirements, found before any code exists |
| Implementation | Developers build the requirements, for example parameterised queries for T2 and T7 |
| Testing | The same kinds of flaw can be tested later. Task C found SQL injection and XSS in the code (like T2, T7 and T8). Task D tests SQL injection on the running app |
| Release | Task E lists the components in the container (an SBOM), so the supply chain is known |

This is a draft. It is built from the threat table above. I check it again before I use it in the report.

## Limits

- All 26 threats are on the Level 1 diagram. The Level 0 diagram has none.
- Three parts of the system (Admin, Payment Provider and Shipping Provider) are my own assumptions. Their threats are only as good as those assumptions.
- "Mitigated" means the mitigation is in the design. It is not built or tested.
- A threat model lists the threats that I thought of. It does not find flaws in real code (general view, not from the files).
