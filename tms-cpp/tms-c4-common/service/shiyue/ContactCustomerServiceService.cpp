#include "stdafx.h"
#include "ContactCustomerServiceService.h"
#include "dao/shiyue/ContactCustomerServiceDAO.h"

ContactCustomerServiceDTO::Wrapper ContactCustomerServiceService::getInfo()
{
    auto data = ContactCustomerServiceDTO::createShared();

    ContactCustomerServiceDAO dao;
    auto phoneConfig = dao.selectPhoneConfig();

    std::string phone = "0375-7777777";
    if (phoneConfig && !phoneConfig->getConfigValue().empty())
    {
        phone = phoneConfig->getConfigValue();
    }

    data->name = "Zero One TMS Service";
    data->phone = phone;
    data->workingHours = "09:00-18:00";
    data->welcomeText = "Welcome to Zero One TMS.";
    data->quickQuestions = oatpp::List<QuickQuestionDTO::Wrapper>::createShared();

    auto q1 = QuickQuestionDTO::createShared();
    q1->question = "How to create a waybill?";
    q1->answer = "Open the waybill page and create a waybill.";
    q1->keywords = {"waybill", "create"};
    data->quickQuestions->push_back(q1);

    auto q2 = QuickQuestionDTO::createShared();
    q2->question = "How is the expense settled?";
    q2->answer = "The expense is settled from the waybill detail page.";
    q2->keywords = {"expense", "settle"};
    data->quickQuestions->push_back(q2);

    auto q3 = QuickQuestionDTO::createShared();
    q3->question = "The vehicle location is inaccurate";
    q3->answer = "Check the driver location permission and report location again.";
    q3->keywords = {"location", "gps"};
    data->quickQuestions->push_back(q3);

    auto q4 = QuickQuestionDTO::createShared();
    q4->question = "Cannot log in";
    q4->answer = "Check the account and password, then contact the administrator.";
    q4->keywords = {"login", "account"};
    data->quickQuestions->push_back(q4);

    return data;
}
