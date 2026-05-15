#!/bin/bash

# Restore script for Banking System

echo "╔═══════════════════════════════════════════════════════════╗"
echo "║           BANKING SYSTEM RESTORE UTILITY                  ║"
echo "╚═══════════════════════════════════════════════════════════╝"

BACKUP_DIR="data/backup"
DATA_DIR="data"

# List available backups
echo ""
echo "📋 Available backups:"
ls -1 "${BACKUP_DIR}"/*.tar.gz 2>/dev/null | nl

BACKUP_COUNT=$(ls -1 "${BACKUP_DIR}"/*.tar.gz 2>/dev/null | wc -l)

if [ $BACKUP_COUNT -eq 0 ]; then
    echo "  No backups found!"
    exit 1
fi

echo ""
echo -n "Enter backup number to restore: "
read choice

# Get selected backup file
BACKUP_FILE=$(ls -1 "${BACKUP_DIR}"/*.tar.gz 2>/dev/null | sed -n "${choice}p")

if [ -z "$BACKUP_FILE" ]; then
    echo "❌ Invalid selection!"
    exit 1
fi

echo ""
echo "⚠️  WARNING: This will overwrite current data!"
echo -n "Are you sure you want to restore from $(basename "$BACKUP_FILE")? (y/n): "
read confirm

if [ "$confirm" != "y" ] && [ "$confirm" != "Y" ]; then
    echo "❌ Restore cancelled."
    exit 0
fi

# Create temporary directory
TEMP_DIR=$(mktemp -d)

echo ""
echo "📦 Extracting backup..."
cd "$TEMP_DIR"
tar -xzf "$BACKUP_FILE"

# Restore files
echo "📁 Restoring data files..."

if [ -f "${TEMP_DIR}/"*/accounts.dat ]; then
    cp "${TEMP_DIR}/"*/accounts.dat "${DATA_DIR}/"
    echo "  ✓ accounts.dat"
fi

if [ -f "${TEMP_DIR}/"*/transactions.dat ]; then
    cp "${TEMP_DIR}/"*/transactions.dat "${DATA_DIR}/"
    echo "  ✓ transactions.dat"
fi

if [ -f "${TEMP_DIR}/"*/loans.dat ]; then
    cp "${TEMP_DIR}/"*/loans.dat "${DATA_DIR}/"
    echo "  ✓ loans.dat"
fi

# Cleanup
cd /
rm -rf "$TEMP_DIR"

echo ""
echo "✅ Restore completed successfully!"
echo "   Backup: $(basename "$BACKUP_FILE")"
echo ""
echo "⚠️  Please restart the banking system to apply changes."
