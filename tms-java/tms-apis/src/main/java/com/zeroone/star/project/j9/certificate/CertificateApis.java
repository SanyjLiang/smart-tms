package com.zeroone.star.project.j9.certificate;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j9.certificate.CertificateReminderSettingDTO;
import com.zeroone.star.project.query.j9.certificate.CertificatePageQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j9.certificate.CertificateListVO;
import com.zeroone.star.project.vo.j9.certificate.CertificateReminderSettingVO;

/**
 * 到期证件接口
 */
public interface CertificateApis {

    /**
     * 获取到期证件列表（条件+分页）
     */
    JsonVO<PageDTO<CertificateListVO>> queryCertificatePage(CertificatePageQuery query);

    /**
     * 获取到期时间设置
     * 返回 {"typeList":[{"type":1,"days":3}...]} 结构，前端按 data.typeList 取值
     */
    JsonVO<CertificateReminderSettingVO> queryReminderTime();

    /**
     * 修改到期时间设置
     *
     * @param setting 各证件类型的提醒天数设置
     */
    JsonVO<String> modifyReminderTime(CertificateReminderSettingDTO setting);
}
