use anyhow::Result;
use tracing::{info, error};
use tracing_subscriber;

mod ui;
mod vm_control;
mod config;

#[tokio::main]
async fn main() -> Result<()> {
    // Initialize logging
    tracing_subscriber::fmt()
        .with_max_level(tracing::Level::INFO)
        .init();

    info!("GhostBrowser Launcher v0.1.0 starting...");

    // Load configuration
    let config = config::Config::load()?;
    info!("Configuration loaded");

    // Initialize system tray
    let tray = ui::SystemTray::new()?;
    info!("System tray initialized");

    // Create main window (hidden by default)
    let window = ui::BrowserWindow::new(&config)?;
    info!("Browser window created");

    // Start event loop
    info!("Starting event loop...");
    ui::run_event_loop(tray, window).await?;

    info!("GhostBrowser Launcher shutting down");
    Ok(())
}
