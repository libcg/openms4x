"""Paths of the local stock MS43 dumps in roms/ (one 512 KB image per version).

The dumps are the user's own and are never tracked. Scripts look them up here so the
path pattern lives in one place; STOCK_<version> or a command-line override still wins.
"""
import os

VERSIONS = ('430037', '430055', '430056', '430064', '430066', '430069', '430070')


def stock_rel(ver):
    """Repository-relative path of the stock dump for version ver (str or int)."""
    return 'roms/MS%s.bin' % ver


def stock_candidates(ver):
    return (stock_rel(ver),)
