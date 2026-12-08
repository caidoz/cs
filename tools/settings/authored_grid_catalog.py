"""Reviewed grid merchandise labels in stable ko/en/ja/zh-Hans/zh-Hant/es/pt/fr/de/th/id/vi order."""
DATA='''영구 성장|Permanent Growth|永続成長|永久成长|永久成長|Mejoras permanentes|Melhorias permanentes|Améliorations permanentes|Dauerhafte Verbesserungen|การพัฒนาถาวร|Peningkatan permanen|Nâng cấp vĩnh viễn
확장 보기|View Expansion|拡張を見る|查看扩展|查看擴充|Ver expansión|Ver expansão|Voir l'extension|Erweiterung ansehen|ดูการขยาย|Lihat perluasan|Xem mở rộng
완료|Complete|完了|完成|完成|Completado|Concluído|Terminé|Fertig|เสร็จแล้ว|Selesai|Hoàn tất
다음|Next|次|下一步|下一步|Siguiente|Próximo|Suivant|Weiter|ถัดไป|Berikutnya|Tiếp theo
예정|Later|今後|后续|後續|Después|Depois|À venir|Später|ภายหลัง|Nanti|Sắp tới
이전 단계 확장 필요|Prior step needed|前の段階が必要|请先完成前一步|請先完成前一步|Falta paso previo|Etapa anterior|Étape requise|Vorstufe nötig|ต้องผ่านขั้นก่อน|Tahap sebelumnya|Cần bước trước'''
CONTEXT='''진형 %d칸|%d칸|%d slots|%dマス|%d格|%d格|%d cas.|%d esp.|%d cases|%d Feld|%d ช่อง|%d petak|%d ô
진형 %d칸 → %d칸|%d칸 → %d칸|%d → %d slots|%d → %dマス|%d → %d格|%d → %d格|%d → %d casillas|%d → %d espaços|%d → %d cases|%d → %d Felder|%d → %d ช่อง|%d → %d petak|%d → %d ô
진형 단계 완료|완료|Done|完了|完成|完成|Hecho|Feito|Fait|Fertig|เสร็จ|Usai|Xong
진형 다음 단계|다음|Next|次|下一步|下一步|Sig.|Próx.|Suiv.|Weiter|ถัดไป|Lanjut|Tiếp
진형 예정 단계|예정|Later|今後|后续|後續|Luego|Depois|Après|Später|ต่อไป|Nanti|Sau
계정에 영구 적용|계정에 영구 적용|Permanent for this account|このアカウントに永続適用|永久适用于此账号|永久適用於此帳號|Mejora permanente de la cuenta|Melhoria permanente da conta|Amélioration permanente du compte|Dauerhafte Kontoerweiterung|อัปเกรดถาวรสำหรับบัญชีนี้|Peningkatan akun permanen|Nâng cấp vĩnh viễn cho tài khoản'''
def rows():
    result={}
    for line in DATA.splitlines():
        row=line.split('|')
        assert len(row)==12,(line,len(row))
        result[row[0]]=row
    for line in CONTEXT.splitlines():
        key,*row=line.split('|')
        assert len(row)==12,(line,len(row))
        result[key]=row
    return result
