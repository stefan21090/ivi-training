# PROJECT_STATUS — Pratica Deepware · Automotive Infotainment System

**Ultimo aggiornamento:** 20/12/2026 · Chat 04
**Repository:** GitHub `stefan21090/ivi-training`. Cronologia riscritta il 20/12 (email noreply); il repository precedente è archiviato come `ivi-training-old` (privato).
**Piano di riferimento:** `PIANO_PERCORSO.md` v1.1 (19/12)

---

## 1. Fase attuale
- FASE 1 – Presentazione e progettazione: **completata** (18/12).
- M0 – Diagnosi e ambiente: **completata** (19/12).
- **M1a – Sintassi C++: in corso** (G1, S1, G2, S2 completati; in corso protezione di `main`, poi S3).

## 2. Milestone
| M | Stato | Data fine | Note |
|---|---|---|---|
| M0 Diagnosi e ambiente | Completata | 19/12 | |
| M1a Sintassi C++ | In corso | | S1–S5, G1–G2. Fatti: G1, S1, G2, S2 |
| M1b Fondamenta | Da iniziare | | C1–C5, G3, L2–L4 |
| M2 Build, test, debug | Da iniziare | | |
| M3 Concorrenza, CAN, Qt | Da iniziare | | |
| GATE | Da iniziare | | |
| M4 Scheletro | Da iniziare | | |
| M5 Dati veicolo | Da iniziare | | |
| M6 Media e impostazioni | Da iniziare | | |
| M8 Consolidamento e release | Da iniziare | | |
| M7 Clima e avvisi | Rinviata | | Dopo l'11/01 |

## 3. Task completati
- M0 – Shell, toolchain, vcan; Git locale; chiave SSH e primo repository su GitHub (18–19/12)
- G1 – `ivi-training` su GitHub, clone via SSH, `.gitignore`, README (19/12)
- S1 – `args.cpp`: argomenti da riga di comando ed exit code, PR #1 (19/12)
- G2 – merge di una PR su GitHub, `pull` fast-forward, `branch -d`, `fetch --prune` (20/12)
- Redirezione stdout/stderr: verifica superata (20/12)
- S2 – `units.cpp`: conversioni km/h↔mph e °C↔°F, PR #2 (20/12)
- Email noreply su GitHub, cronologia riscritta con `git filter-repo`, nuovo repository (20/12)

## 4. Task in corso
- Protezione di `main` (repository pubblico + ruleset: niente push diretti, solo PR)
- Prossimo: S3 `speed_stats.cpp`

## 5. Competenze verificate
| Competenza | Prova | Data |
|---|---|---|
| Git locale: commit, `add -p`, `amend`, branch, rebase con conflitto, merge | git-workshop | 10/2026 |
| C++ procedurale a file singolo, `vector`, lambda con STL (con scheletro) | ex1, ex2 | 10/2026 |
| Teoria bus e interfacce (CAN, LIN, UART, SPI, I²C) | Simulazione 14/12 | 14/12/2026 |
| Shell base: `find`, `grep`, pipe e redirezione, `jobs`/`pgrep`/`kill` | M0 | 18/12/2026 |
| Git: rinomina branch, merge con conflitto, `.gitignore`, `reset --soft`, `restore --staged` | M0 | 18/12/2026 |
| Ambiente: vcan in WSL, toolchain completa | M0 | 18/12/2026 |
| SSH: chiave ed25519, fingerprint host; Git remoto: `remote add`, `push -u` | M0 | 19/12/2026 |
| Git/GitHub: `clone` via SSH, branch per esercizio, apertura di una PR | G1, S1 | 19/12/2026 |
| C++: `main(argc, argv)`, `std::cout`/`std::cerr`, exit code, `if`/`else if` | S1 | 19/12/2026 |
| Git remoto: merge di una PR, `pull` fast-forward, remote-tracking branch, `fetch --prune` | G2 | 20/12/2026 |
| Redirezione: `>`, `2>`, `> file 2>&1`, `2> /dev/null` | Verifica 20/12 | 20/12/2026 |
| C++: funzioni pure, `const`, `std::string`, `std::stod`, `std::fixed`/`std::setprecision`, `&&` | S2 | 20/12/2026 |
| C++: divisione intera vs decimale, confronto di `char*` con `==`, separazione logica/presentazione | Verifica S2 | 20/12/2026 |

## 6. Competenze da consolidare
| Competenza | Priorità |
|---|---|
| Sintassi C++ di base (I/O, file, funzioni, classi) | Massima |
| Lettura delle specifiche alla lettera | Alta |
| Creare il branch prima di iniziare; niente push su `main` | Alta |
| Comando / opzione / argomento nella shell | Molto alta |
| Percorso relativo vs assoluto | Alta |
| RAII, ownership, smart pointer | Alta |
| C++ oltre il C (riferimenti, `const`, classi) | Alta |
| Multi-file, CMake | Alta |
| gdb, sanitizer, GoogleTest | Alta |
| Thread e sincronizzazione | Alta |
| `argv[argc]` nullo; `switch` con `default` | Media |
| Cosa cancella `fetch --prune` | Media |
| VS Code aperto da WSL, fine riga LF | Media |
| Crittografia asimmetrica in SSH | Media |
| Git remoto: review di una PR, `pull` non fast-forward | Media |
| Messaggi di commit descrittivi (imperativo, maiuscola) | Media |
| Segnali (SIGINT vs SIGKILL) | Media |
| Linux oltre i comandi base | Media |
| Qt | Media |
| ISO-TP / UDS | Media |
| Nomi solo ASCII nel codice | Bassa |
| Docker | Bassa (dopo l'11/01) |

## 7. Problemi tecnici incontrati
- `g++ -o cpp/hello.cpp` ha sovrascritto il sorgente non committato: attenzione all'ordine di `-o`, committare presto.
- S1: spazi finali e newline mancante a fine file; diventeranno automatici con `clang-format` (M2).
- S2: due commit pushati direttamente su `main` (branch dimenticato), corretti con un branch e la PR #2. Da qui la protezione di `main`.
- `fetch.prune` non impostato: prune manuale.

## 8. Decisioni architetturali
| ID | Decisione | Stato |
|---|---|---|
| ADR-001 | Due processi (`vehicle_sim`, `ivi_hmi`) su bus CAN virtuale `vcan0` | Proposta |
| ADR-002 | Core senza dipendenze Qt | Proposta |
| ADR-003 | Ricezione CAN su thread dedicato; HMI legge lo stato a 30 Hz | Proposta |
| ADR-004 | Errori previsti con valori di ritorno; eccezioni solo all'avvio | Proposta |
| ADR-005 | Qt Widgets per l'MVP, QML come estensione | Proposta |
| ADR-006 | Nessun `new` senza proprietario | Proposta |

## 9. Ambiente
| Voce | Valore |
|---|---|
| Sistema | Windows 11 + WSL2 Ubuntu 26.04 |
| `vcan` in WSL | Sì (va ricreata a ogni riavvio di WSL) |
| Toolchain | g++, cmake, gdb, Qt 6, can-utils |
| GitHub | `stefan21090`, SSH (ed25519), email noreply |

## 10. Prossimi obiettivi
1. Protezione di `main` su GitHub.
2. S3 `speed_stats.cpp`.
3. S4, S5 e la verifica M1a (`trip_stats`).
