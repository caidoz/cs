"""Send an explicitly authored operations JSON file to a configured server.

No credentials, recipients, reward amounts, or live endpoint are built in.
"""
import argparse
import json
import os
from pathlib import Path
import sys
import urllib.error
import urllib.parse
import urllib.request


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('operation', choices=['mail', 'maintenance'])
    p.add_argument('--file', type=Path, required=True)
    p.add_argument('--url', required=True, help='Server base URL (HTTPS outside localhost)')
    p.add_argument('--submit', action='store_true', help='Actually POST; otherwise validate and print only')
    args = p.parse_args()
    parsed = urllib.parse.urlsplit(args.url)
    if parsed.username or parsed.password or parsed.query or parsed.fragment:
        p.error('Use a base URL without credentials, query, or fragment')
    if parsed.scheme != 'https' and not (parsed.scheme == 'http' and parsed.hostname in ('localhost', '127.0.0.1', '::1')):
        p.error('HTTPS is required outside localhost')
    data = json.loads(args.file.read_text(encoding='utf-8-sig'))
    if not isinstance(data, dict):
        p.error('JSON must be an object')
    if args.operation == 'mail':
        if not all(k in data for k in ('key', 'title', 'body', 'sender', 'rewards', 'expires_at')):
            p.error('Missing mail fields')
        if bool(data.get('users')) == bool(data.get('all_existing_players')):
            p.error('Choose users OR all_existing_players')
        if not data['rewards'] or any(g.get('kind') not in ('gold', 'coin', 'heart', 'hammer') or
                                     not isinstance(g.get('amount'), int) or g['amount'] <= 0
                                     for g in data['rewards']):
            p.error('Rewards must use gold/coin/heart/hammer with positive integer amounts')
    elif not all(k in data for k in ('title', 'message', 'starts_at', 'ends_at', 'enabled')):
        p.error('Missing maintenance fields')
    endpoint = args.url.rstrip('/')+'/ops/'+args.operation
    if not args.submit:
        print('PREVIEW '+endpoint)
        print(json.dumps(data, ensure_ascii=False, indent=2))
        return
    key = os.environ.get('INSAM_OPERATIONS_KEY', '')
    if len(key) < 32:
        p.error('Set INSAM_OPERATIONS_KEY to the server operations key (32+ characters)')
    request = urllib.request.Request(endpoint,
                                    data=json.dumps(data, ensure_ascii=False).encode('utf-8'),
                                    headers={'Authorization': 'Bearer '+key,
                                             'Content-Type': 'application/json'}, method='POST')
    try:
        with urllib.request.urlopen(request, timeout=30) as response:
            print(response.read().decode('utf-8'))
    except urllib.error.HTTPError as error:
        print(f'HTTP {error.code}: {error.read().decode("utf-8", errors="replace")}', file=sys.stderr)
        raise SystemExit(1)
    except urllib.error.URLError as error:
        print(f'Request failed: {error.reason}. Retry the SAME mail campaign key.', file=sys.stderr)
        raise SystemExit(1)


if __name__ == '__main__':
    main()
