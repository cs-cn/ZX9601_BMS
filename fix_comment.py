with open(r'd:\BMS\ZX9601_BMS\USER\src\main.c', 'r', encoding='utf-8') as f:
    content = f.read()
old = '''    /* 每小时最多写一笔；记录"本小时最后一次异常采样"的电压/温度（非最大值）
     * - OC 电压：仅 gBMS_ST&0x01 时更新为当前 BAT_V + 时间
     * - 温度：任意异常时更新为当前 NTC_T + 时间
     * 落盘：跨小时 / 异常结束 */'''
new = '''    /* 每分钟记录一次电池数据到Flash（0x8000开始32KB区域）
     * 索引保存在Flash 0xFC00（追加方式）；写满2048条后停止
     * 0xFC00: sErrLogIndex(2B LE) + magic 0xA55A(2B) */'''
if old in content:
    content = content.replace(old, new, 1)
    with open(r'd:\BMS\ZX9601_BMS\USER\src\main.c', 'w', encoding='utf-8') as f:
        f.write(content)
    print('Done')
else:
    print('Not found')
