# Task B: Threat Modelling (STRIDE)

This folder holds the threat model for an e-commerce website.
I made it with OWASP Threat Dragon (desktop v2.6.2), using STRIDE (Shostack, 2014).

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

## Deep Analysis: Three Complex Threats

The table above gives one standard mitigation per threat. Three threats need more than that, because the attack is not a single technical flaw. Each is examined here for its full attack surface, and the mitigation is made specific to this system.

### T19: Refund for another user's order (Elevation of privilege)

**Why this is complex.** T19 is not a coding mistake like SQL injection. It is a missing check in business logic: the system asks "is this user a seller or an admin?" but not "does this user own this specific record?". This pattern is called Insecure Direct Object Reference (IDOR), part of the Broken Access Control category in the OWASP Top 10 (OWASP Foundation, 2021): an ID in a URL or form (`product_id`, `order_id`) that the server trusts without checking ownership.

**Evidence from the code.** This exact mistake is real, not hypothetical, in the lab web app used for Tasks C, D and E. The route `/edit/<int:product_id>` checks only `user['is_seller'] or user['is_admin']` before letting the request update any product ID. It never compares the product's `seller_name` to the logged-in user. One route in the same file, `/product/<int:product_id>`, does the comparison correctly (`current_user['is_admin'] or (current_user['username'] == product['seller_name'])`). This shows the flaw is not that ownership checks are hard to write. It is that a developer can write the check correctly in one place and forget it in another, and nothing stops a half-protected route from shipping.

**The attack surface.** The same pattern can appear anywhere IDs are trusted from the client: `/delete/<int:product_id>`, a refund endpoint, an order-status endpoint, or an admin report filtered by `user_id`. One missed check is enough. An attacker does not need to guess a password. They only need a valid low-privilege account (for example, any seller account) and a sequential ID.

**Tailored mitigation.**
- Every route that takes an ID of a specific user's resource must load the record first, then check `record.owner == session.user` (or `is_admin`), before any read or write. A missed check in one route must not be fixable by patching that route alone.
- Add this check as a single reusable function (for example `require_ownership(record, user)`), used by every route that touches an order, refund or product, so the check cannot be forgotten in a new route.
- Add an automated test for every "modify a resource" route: log in as user A, try to act on a resource owned by user B, and assert the server refuses it. This turns a logic gap into a test failure instead of a silent flaw, which static analysis tools like Semgrep (Task C) do not reliably catch, because the code "looks" like it checks permissions.

### T13: Fake payment approval (Spoofing)

**Why this is complex.** The checkout flow in this design crosses a trust boundary: the shop's own server does not decide whether a payment succeeded, an external Payment Provider does, and tells the shop about it afterwards. The attacker's goal is not to break the shop's code. It is to make the shop believe a message came from the Payment Provider when it did not.

**The attack surface.** There are three separate places this can go wrong, not one:
1. The channel: if the "payment succeeded" message travels over plain HTTP, or the shop accepts it from any source IP, an attacker can send a forged message directly.
2. The content: if the shop trusts a flag like `status=paid` in a request body without checking a signature, an attacker who can intercept or replay one real message can replay it for a different order.
3. The order link: if the message only carries an order ID and a status, with no binding to the amount actually charged, an attacker could, in principle, trigger a "paid" message for an order whose price was tampered with by T11 (price changed in the browser), chaining two threats together.

**Tailored mitigation.**
- Verify the Payment Provider's cryptographic signature on every incoming payment message, using a shared secret or public key set up out of band, not something the attacker can supply in the request.
- Before marking an order paid, call back to the Payment Provider's own API to confirm the payment status directly, rather than trusting the inbound message alone (defence in depth, matching the Task A fix pattern of a second check).
- Store the price charged inside the signed payment confirmation, and compare it against the order's price in the database. A mismatch means either T11 or T13 happened, and the order must be held for manual review, not auto-completed.

### T21: Admin account taken over (Spoofing)

**Why this is complex.** T21 is not just "an attacker guesses the admin password". It is the threat with the widest effect in the whole model. One admin session unlocks T20 (open admin pages), T22 (delete any product), T23 (edit the audit log's own view) and T24 (see personal data in reports) at the same time. Modelling it as one row with one severity understates it: the real risk is the combination.

**Evidence from Task D.** This is not theoretical. The Task D exploit on the lab web app's `/login` route used a UNION-based SQL injection to extract the real `admin` password straight out of the `users` table, without guessing anything. That attack reached exactly this threat: full admin takeover through a single unauthenticated request. It shows that T21 does not need a weak password; a different, unrelated flaw (SQL injection, which is really T2's mechanism) can deliver the same outcome.

**The attack surface.** Because T21 can be reached through more than one path (password guessing, SQL injection, a stolen session cookie from T4), a mitigation aimed only at "stronger admin passwords" leaves the other paths open.

**Tailored mitigation.**
- Fix the mechanism, not just the account: the parameterised queries that close T2 and T7 also close this path into T21, which is why Task C's fix (Task C evidence, `c122a43`) directly protects T21 too.
- Require MFA for the admin role specifically, so that even a leaked or injected password is not enough on its own.
- Scope admin sessions short, and re-check the admin flag from the database on every admin-route request (not just at login), so a session hijacked after the fact (T4) cannot be used indefinitely.

## Limits

- All 26 threats are on the Level 1 diagram. The Level 0 diagram has none.
- Three parts of the system (Admin, Payment Provider and Shipping Provider) are my own assumptions. Their threats are only as good as those assumptions.
- "Mitigated" means the mitigation is in the design. It is not built or tested.
- A threat model lists the threats that I thought of. It does not find flaws in real code, except where the deep analysis above cites real evidence from Tasks C and D (general view, not from the files, for the rest).

## Sources

- Shostack, A. (2014). *Threat modeling: Designing for security*. Wiley.
- OWASP Foundation. (2021). *OWASP Top 10*. https://owasp.org/www-project-top-ten/
