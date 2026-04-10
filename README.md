# HFT-Arbitrage-System
A high-fidelity, real-time trading simulation dashboard designed for monitoring high-frequency trading (HFT) executions and autonomous agent health. It combines advanced React state management with physics-based price simulation to create a "live" market environment.
⚡ ALPHA_V3 | HFT Execution Terminal
ALPHA_V3 is a high-performance, real-time trading simulation dashboard designed for professional market monitoring. Featuring a "Void-Dark" aesthetic with "Ember-Orange" accents, it provides a high-fidelity environment for tracking algorithmic trading signals and autonomous agent health.

📖 Project Overview
This dashboard is a sophisticated React-based application that simulates the complex data flow of a modern quantitative trading floor. Unlike static dashboards, ALPHA_V3 utilizes a momentum-based physics engine to generate price action, ensuring charts flow with natural market weight rather than erratic random jitter.

The UI is optimized for low-latency visual feedback, featuring a smooth Area Chart with custom SVG filters, a live execution ledger, and a multi-agent monitoring system.

🚀 Key Features
Momentum Price Engine: Realistic price trends calculated using velocity and friction logic.

StoVest Visual Aesthetic: High-contrast UI featuring glowing borders, scanline background effects, and a custom CSS grid.

Live Trade Ledger: A millisecond-precise feed that logs high-frequency BUY/SELL executions via a synchronized Zustand store.

Performance Charting: Smooth monotone interpolation with an Ember-gradient area fill for trend identification.

Agent Status Monitoring: Real-time feedback from modular trading agents (Sensor, Alpha, and Risk) with animated pulse indicators.

🛠️ Tech Stack
Framework: React.js (Vite)

State Management: Zustand

Charts: Recharts (Custom SVG Gradients)

Styling: Tailwind CSS

Icons: Lucide-React

Fonts: JetBrains Mono (Data) & Bebas Neue (Display)

📂 Project Structure
Plaintext
src/
├── components/
│   ├── AgentRow.jsx    # Status tracking for autonomous bots
│   ├── PriceChart.jsx  # SVG-accelerated market visualization
│   ├── StatCard.jsx    # Metric summaries (P&L, Current Price)
│   └── TradeTable.jsx  # Scrolling live execution feed
├── store/
│   └── useTradeStore.js # Centralized state for HFT data synchronization
├── App.jsx             # Main dashboard assembly and simulation logic
├── index.css           # Global styles and custom grid/scanline effects
└── tailwind.config.js  # Custom theme configuration (Void-Dark / Ember)
📦 Getting Started
Clone the Repository

Bash
git clone https://github.com/your-username/alpha-v3.git
cd alpha-v3
Install Dependencies

Bash
npm install
Launch the Development Server

Bash
npm run dev
⚙️ Customization
You can tune the "market volatility" within App.jsx by adjusting the change factor in the setInterval block:

JavaScript
// Increase the multiplier (e.g., * 100) for more aggressive price swings
const change = (Math.random() - 0.5) * 40;
