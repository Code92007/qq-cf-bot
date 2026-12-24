"""Curated classic problem models and owner-scoped, self-reported progress."""
from __future__ import annotations

import json
from datetime import datetime, timezone
from pathlib import Path

from .core import ChallengeError


class ClassicProblems:
    def __init__(self, web):
        self.web = web
        catalog = json.loads((Path(__file__).with_name('web') / 'classics-data.json').read_text())
        self.items = {'node:' + node['id']: {'new', 'learning', 'mastered'} for node in catalog['nodes']}
        self.items.update({'problem:' + problem['id']: {'new', 'done'}
                           for node in catalog['nodes'] for problem in node['problems']})
        with self.web.service.store._connect() as db:
            db.execute('''create table if not exists classic_progress(
                owner_id integer not null, item_key text not null, value text not null,
                updated_at text not null, primary key(owner_id,item_key),
                foreign key(owner_id) references web_users(id) on delete cascade)''')

    def state(self, session):
        with self.web.service.store._connect() as db:
            rows = db.execute('select item_key,value from classic_progress where owner_id=?',
                              (session['user_id'],)).fetchall()
        return {'authenticated': True, 'csrfToken': session['csrf_token'],
                'progress': {key: value for key, value in rows
                             if key in self.items and value in self.items[key]}}

    def update(self, session, payload):
        key, value = payload.get('key'), payload.get('value')
        if not isinstance(key, str) or key not in self.items:
            raise ChallengeError('classic_item_not_found', '模型或题目不存在。', 404)
        if not isinstance(value, str) or value not in self.items[key]:
            raise ValueError('进度值不正确。')
        with self.web.service.store._connect() as db:
            if value == 'new':
                db.execute('delete from classic_progress where owner_id=? and item_key=?',
                           (session['user_id'], key))
            else:
                db.execute('''insert into classic_progress(owner_id,item_key,value,updated_at)
                    values(?,?,?,?) on conflict(owner_id,item_key) do update set
                    value=excluded.value,updated_at=excluded.updated_at''',
                           (session['user_id'], key, value, datetime.now(timezone.utc).isoformat()))
        return self.state(session)
