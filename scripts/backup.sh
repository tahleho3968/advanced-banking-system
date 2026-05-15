#!/bin/bash

# Backup script for Banking System

echo "╔═══════════════════════════════════════════════════════════╗"
echo "║           BANKING SYSTEM BACKUP UTILITY                   ║"
echo "╚═══════════════════════════════════════════════════════════╝"

# Configuration
BACKUP_DIR="data/backup"
DATA_DIR="data"
TIMESTAMP=$(date +"%Y%m%d_%H%M%S")
BACKUP_NAME="banking_backup_${TIMESTAMP}"

# Create backup directory
mkdir -p "${BACKUP_DIR}/${BACKUP_NAME}"

# Backup data files
echo ""
echo "📁 Backing up data files..."

if [ -f "${DATA_DIR}/accounts.dat" ]; then
    cp "${DATA_DIR}/accounts.dat" "${BACKUP_DIR}/${BACKUP_NAME}/"
    echo "  ✓ accounts.dat"
fi

if [ -f "${DATA_DIR}/transactions.dat" ]; then
    cp "${DATA_DIR}/transactions.dat" "${BACKUP_DIR}/${BACKUP_NAME}/"
    echo "  ✓ transactions.dat"
fi

if [ -f "${DATA_DIR}/loans.dat" ]; then
    cp "${DATA_DIR}/loans.dat" "${BACKUP_DIR}/${BACKUP_NAME}/"
    echo "  ✓ loans.dat"
fi

# Create archive
echo ""
echo "📦 Creating archive..."
cd "${BACKUP_DIR}"
tar -czf "${BACKUP_NAME}.tar.gz" "${BACKUP_NAME}"
rm -rf "${BACKUP_NAME}"

echo ""
echo "✅ Backup completed successfully!"
echo "   Location: ${BACKUP_DIR}/${BACKUP_NAME}.tar.gz"
echo "   Size: $(du -h "${BACKUP_NAME}.tar.gz" | cut -f1)"

# List all backups
echo ""
echo "📋 Available backups:"
ls -lh "${BACKUP_DIR}"/*.tar.gz 2>/dev/null || echo "  No backups found"

echo ""
